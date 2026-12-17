#include "../include/inst.h"
#include "../include/elf_loader.h"
#include "../include/state.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char** argv) {
    fault_t f;
    core cpu;
    MEM mem;
    DECODED_INST inst;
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
        if (f != FAULT_NONE) {
            fprintf(stderr, "stopped: %s at pc=0x%08x\n", fault_name(f), cpu.pc);
            free_mem(&mem);
            return (int)f;
        }
    }
}
