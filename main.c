#include <stdio.h>
#include <stdlib.h>
#include "state.h"
#include "io.h"


int main(int argc, char **argv)
{
    int exitcode;
    CPU cpu;
    MEM mem;
    DECODED_INST inst;
    init_state(&cpu, &mem);
    emulate(&cpu, &mem, argv[1]);
    while(1)
    {
        fetch_inst(&(cpu.core[0]),&mem, &inst);
        exitcode = exec(&(cpu.core[0]),&mem, &inst);
        if (!exitcode) return exitcode; 
        
    }

}
















// int main(int argc, char **argv)
// {
//     state_ state;
    
//     init_state(&state);
//     printf("initializing debugger\n");

//     if (argc >= 2)
//     {
//         handle_emulate(&state, argv[1]);
//     }

//     while (1)
//     {
//         if (!parse(&state))
//             break;
//     }

//     return 0;
// }