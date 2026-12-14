#include "../include/inst.h"
#include "../include/io.h"
#include "../include/state.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int exitcode;
    core cpu;
    MEM mem;
    DECODED_INST inst;
    if (argc < 2) {
        fputs("usuage: ./rv32 file\n", stdout);
        fflush(stdout);
        _Exit(1);
    }
    init_state(&cpu, &mem);
    emulate(&cpu, &mem, argv[1]);
    while (1) {
        fetch_inst(&cpu, &mem, &inst);
        exitcode = exec(&cpu, &mem, &inst);
        if (exitcode) {
            free_mem(&mem);
            return exitcode;
        }
    }
}
