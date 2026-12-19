#include "../include/elf_loader.h"
#include "../include/state.h"
#include <stdio.h>

#define REG_A0 10
#define REG_A7 17
#define SYS_EXIT 93  // exit syscall number, also used by riscv-tests

static bool handle_ecall(const core* cpu, int* status) {
    if (cpu->x[REG_A7] != SYS_EXIT) {
        return false;
    }
    uint32_t code = cpu->x[REG_A0];
    if (code == 0) {
        *status = 0;
        return true;
    }
    fprintf(stderr, "guest exited with code %u", code);
    if (code & 1) {
        fprintf(stderr, " (riscv-tests: test #%u failed)", code >> 1);
    }
    fputc('\n', stderr);
    *status = (code & 0xFF) ? (int)(code & 0xFF) : 1; // host exit always non-zero on error
    return true;
}

int main(int argc, char** argv) {
    fault_t f;
    core cpu;
    MEM mem;
    DECODED_INST inst;
    int status;
    if (argc < 2) {
        fputs("usage: ./rv32 file.elf\n", stderr);
        return 1;
    }
    init_state(&cpu, &mem);
    if (load_elf(argv[1], &mem, &cpu.pc)) {
        free_mem(&mem);
        return 1;
    }
    while (1) {
        f = fetch_inst(&cpu, &mem, &inst);
        if (f == FAULT_NONE) {
            f = exec(&cpu, &mem, &inst);
        }
        if (f == FAULT_ECALL && handle_ecall(&cpu, &status)) {
            free_mem(&mem);
            return status;
        }
        if (f != FAULT_NONE) {
            fprintf(stderr, "stopped: %s at pc=0x%08x\n", fault_name(f), cpu.pc);
            free_mem(&mem);
            return (int)f;
        }
    }
}
