#ifndef STATE_H
#define STATE_H

#include <stdint.h>
#include <stdbool.h>
#include "fault.h"
#include "mem.h"

// #define CORE_NO 2

// Struct Definitions

typedef struct
{
    uint32_t x[32];
    uint32_t pc;
    uint32_t next_pc;
} core;

/* halting plans of multiple-cores
typedef struct
{
    core cores[CORE_NO];
}CPU; 
*/

typedef struct
{
    uint8_t opcode;
    uint8_t rd;
    uint8_t funct3;
    uint8_t rs1;
    uint8_t rs2;
    uint8_t funct7;

    int32_t immI;
    int32_t immS;
    int32_t immB;
    int32_t immU;
    int32_t immJ;

}DECODED_INST;

// Function Templates
void init_state(core *, MEM *);
fault_t fetch_inst(core *, MEM *, DECODED_INST *);
fault_t exec(core *, MEM *, DECODED_INST *);

#endif 
