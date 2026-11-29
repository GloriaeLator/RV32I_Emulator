#ifndef STATE_H
#define STATE_H

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define CORE_NO 2
#define BLOCK_SIZE ((uint32_t)4*1024)
#define MEM_BLOCKS ((uint32_t)4*1024)


// Struct Definitions

typedef struct
{
    bool valid;
    bool dirty;
    uint32_t tag;
    uint8_t data[32];
}cacheline;

typedef struct
{
    int32_t x[32];
    uint32_t pc;
    cacheline L1I[128];
    cacheline L1D[128];
}core;

typedef struct
{
    core cores[CORE_NO];
}CPU; 

typedef struct
{
    uint8_t *mem_blocks[MEM_BLOCKS];
}MEM;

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

typedef enum
{
    FAULT_INVALID_OPCODE,
    FAULT_INVALID_REGISTER,
    FAULT_PC_OUT_OF_BOUNDS,
    FAULT_STACK_OVERFLOW,
    FAULT_STACK_UNDERFLOW,
    FAULT_MEMORY_OUT_OF_BOUNDS,
    FAULT_UNALIGNED_ACCESS,
    FAULT_BREAKPOINT_VIOLATION

}fault_t;

// Function Templates
void init_state(CPU *cpu, MEM *mem);
void fetch_inst(core *cr, MEM *mem, DECODED_INST *inst);
int exec(core *cpu, MEM *mem, DECODED_INST *inst);


#endif 
