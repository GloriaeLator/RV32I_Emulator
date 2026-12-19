#ifndef MEM_H
#define MEM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "fault.h"


#define BLOCK_SIZE ((uint32_t)4 * 1024)
#define MEM_BLOCKS ((uint32_t)4 * 1024)

#define MEM_BASE ((uint32_t)0x80000000)
#define MEM_SIZE ((uint64_t)BLOCK_SIZE * MEM_BLOCKS)

typedef struct {
    bool valid;
    bool dirty;
    uint32_t tag;
    uint8_t data[32];
} cacheline;

typedef struct {
    cacheline L1I[128];
    cacheline L1D[128];
} cache;

typedef struct {
    uint8_t* mem_blocks[MEM_BLOCKS];
} MEM;

fault_t read_mem(MEM* mem, uint32_t address, size_t bytes, uint32_t* out);
fault_t write_mem(MEM* mem, uint32_t address, uint32_t value, size_t bytes);
void free_mem(MEM *mem);

fault_t read_mem_buf(MEM *mem, uint32_t address, size_t bytes, void* buf);
fault_t write_mem_buf(MEM *mem, uint32_t address, size_t bytes, const void* buf);

#endif
