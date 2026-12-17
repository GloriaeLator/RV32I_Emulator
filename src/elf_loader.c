#include "../include/elf_loader.h"

#include "../include/mem.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <elf.h>
#include <string.h>

static inline void w_err(const char* err) {
    (void)!write(STDERR_FILENO, err, strlen(err));
}

static int read_file(const char* path, const uint8_t** buf, size_t* size) {
    if (path == NULL) {
        w_err("path is empty/invalid\n");
        return 1;
    }
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        w_err("file open failed \n");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) < 0) {
        close(fd);
        w_err("file status fetch failed\n");
        return 1;
    }

    if (!S_ISREG(st.st_mode)) {
        close(fd);
        w_err("not a regular file\n");
        return 1;
    }
    if (st.st_size == 0) {
        close(fd);  // mmap of length 0 fails with EINVAL
        w_err("file is empty\n");
        return 1;
    }

    *size = (size_t)st.st_size;
    void* map = mmap(NULL, *size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);  // the mapping stays valid after the descriptor is closed

    if (map == MAP_FAILED) {
        w_err("mmap failed :(\n");
        return 1;
    }
    *buf = map;
    return 0;
}

static int check_header(const Elf32_Ehdr* hdr, size_t size) {
    if (size < sizeof(Elf32_Ehdr)) {
        w_err("File too small to be an ELF file\n");
        return 1;
    }
    if (hdr->e_ident[EI_MAG0] != ELFMAG0 || hdr->e_ident[EI_MAG1] != ELFMAG1 ||
        hdr->e_ident[EI_MAG2] != ELFMAG2 || hdr->e_ident[EI_MAG3] != ELFMAG3) {
        w_err("Magic bytes didn't match\n");
        return 1;
    }
    if (hdr->e_ident[EI_CLASS] != ELFCLASS32) {
        w_err("Not a 32-bit ELF file\n");
        return 1;
    }

    if (hdr->e_ident[EI_DATA] != ELFDATA2LSB) {
        w_err("Not a little-endian ELF file\n");
        return 1;
    }
    if (hdr->e_ident[EI_VERSION] != EV_CURRENT || hdr->e_version != EV_CURRENT) {
        w_err("Unsupported ELF version\n");
        return 1;
    }
    if (hdr->e_type != ET_EXEC) {
        w_err("Not a executable file\n");
        return 1;
    }
    if (hdr->e_machine != EM_RISCV) {
        w_err("Not a RISC_V binary\n");
        return 1;
    }

    if (hdr->e_flags & EF_RISCV_RVC) {
        w_err("Binary uses compressed (C) instructions, which are not supported\n");
        return 1;
    }
    if (hdr->e_flags & EF_RISCV_RVE) {
        w_err("RV32E binaries are not supported\n");
        return 1;
    }
    if ((hdr->e_flags & EF_RISCV_FLOAT_ABI) != EF_RISCV_FLOAT_ABI_SOFT) {
        w_err("Binary uses a hardware floating-point ABI, which is not supported\n");
        return 1;
    }
    if (hdr->e_entry % 4 != 0) {
        w_err("Entry point is not 4-byte aligned\n");
        return 1;
    }
    if (hdr->e_ehsize != sizeof(Elf32_Ehdr)) {
        w_err("Unexpected ELF header size\n");
        return 1;
    }

    if (hdr->e_phnum == 0) {
        w_err("No program headers\n");
        return 1;
    }
    if (hdr->e_phentsize != sizeof(Elf32_Phdr)) {
        w_err("Unexpected program header size\n");
        return 1;
    }

    if ((uint64_t)hdr->e_phoff + ((uint64_t)hdr->e_phnum * hdr->e_phentsize) > size) {
        w_err("Program header table extends past end of file\n");
        return 1;
    }

    return 0;
}

static int load_segments(const uint8_t* buf, size_t size, MEM* mem) {
    const Elf32_Ehdr* hdr = (const Elf32_Ehdr*)buf;
    const uint64_t mem_size = (uint64_t)BLOCK_SIZE * MEM_BLOCKS;
    bool entry_ok = false;
    bool loaded = false;

    for (uint16_t i = 0; i < hdr->e_phnum; i++) {
        const Elf32_Phdr* ph =
            (const Elf32_Phdr*)(buf + hdr->e_phoff + ((size_t)i * hdr->e_phentsize));
        if (ph->p_type != PT_LOAD) {
            continue;
        }
        if (ph->p_filesz > ph->p_memsz) {
            w_err("Segment's file size is larger than its memory size\n");
            return 1;
        }
        // 64-bit math so that the sums cannot overflow
        if ((uint64_t)ph->p_offset + ph->p_filesz > size) {
            w_err("Segment extends past end of file\n");
            return 1;
        }
        if ((uint64_t)ph->p_vaddr + ph->p_memsz > mem_size) {
            w_err("Segment does not fit in emulator memory (16 MiB)\n");
            return 1;
        }

        if (write_mem_buf(mem, ph->p_vaddr, ph->p_filesz, buf + ph->p_offset) != FAULT_NONE) {
            w_err("Out of memory while loading segment\n");
            return 1;
        }
        loaded = true;

        // The entry point must land inside an executable segment
        if ((ph->p_flags & PF_X) && hdr->e_entry >= ph->p_vaddr &&
            (uint64_t)hdr->e_entry + 4 <= (uint64_t)ph->p_vaddr + ph->p_memsz) {
            entry_ok = true;
        }
    }

    if (!loaded) {
        w_err("No loadable segments\n");
        return 1;
    }
    if (!entry_ok) {
        w_err("Entry point is not inside an executable segment\n");
        return 1;
    }
    return 0;
}

int load_elf(const char* path, MEM* mem, uint32_t* entry) {
    const uint8_t* buf = NULL;
    size_t size = 0;
    if (read_file(path, &buf, &size)) {
        return 1;
    }

    const Elf32_Ehdr* hdr = (const Elf32_Ehdr*)buf;
    int ret = check_header(hdr, size);
    if (ret == 0) {
        free_mem(mem);  // make sure the memory is empty
        ret = load_segments(buf, size, mem);
    }
    if (ret == 0) {
        *entry = hdr->e_entry;
    }

    munmap((void*)buf, size);
    return ret;
}
