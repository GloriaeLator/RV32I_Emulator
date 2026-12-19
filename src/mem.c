#include "../include/mem.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Mem

static bool in_window(uint32_t address, size_t bytes) {
    return (bool)(address >= MEM_BASE && (uint64_t)(address - MEM_BASE) + bytes <= MEM_SIZE);
}

static bool in_range(uint32_t address, size_t bytes) {
    return (bool)(bytes >= 1 && bytes <= 4 && in_window(address, bytes));
}

fault_t read_mem(MEM* mem, uint32_t address, size_t bytes, uint32_t* out) {
    if (!in_range(address, bytes)) {
        return FAULT_LOAD_ACCESS;
    }
    address -= MEM_BASE;
    uint32_t bytevalue = 0;
    for (size_t i = 0; i < bytes; i++) {
        uint32_t addr = address + (uint32_t)i;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = (addr % BLOCK_SIZE);
        uint8_t b = 0;
        if (mem->mem_blocks[n] != NULL) {
            b = *(mem->mem_blocks[n] + offset);
        }
        bytevalue |= ((uint32_t)b << (8 * i));
    }
    *out = bytevalue;
    return FAULT_NONE;
}

fault_t write_mem(MEM* mem, uint32_t address, uint32_t value, size_t bytes) {
    if (!in_range(address, bytes)) {
        return FAULT_STORE_ACCESS;
    }
    address -= MEM_BASE;
    for (size_t i = 0; i < bytes; i++) {
        uint32_t n = (address + (uint32_t)i) / BLOCK_SIZE;
        if (mem->mem_blocks[n] == NULL) {
            mem->mem_blocks[n] = calloc(1, (size_t)BLOCK_SIZE);
            if (mem->mem_blocks[n] == NULL) {
                return FAULT_OUT_OF_MEMORY;
            }
        }
    }
    for (size_t i = 0; i < bytes; i++) {
        uint32_t addr = address + (uint32_t)i;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = (addr % BLOCK_SIZE);
        *(mem->mem_blocks[n] + offset) = (uint8_t)((value >> (8 * i)) & 0xFF);
    }
    return FAULT_NONE;
}

static bool in_range_buf(uint32_t address, size_t bytes) {
    return in_window(address, bytes);
}

fault_t read_mem_buf(MEM* mem, uint32_t address, size_t bytes, void* buf) {
    if (!in_range_buf(address, bytes)) {
        return FAULT_LOAD_ACCESS;
    }
    address -= MEM_BASE;
    uint8_t* out = buf;
    size_t done = 0;
    while (done < bytes) {
        uint32_t addr = address + (uint32_t)done;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = addr % BLOCK_SIZE;
        size_t chunk = BLOCK_SIZE - offset;
        if (chunk > bytes - done) {
            chunk = bytes - done;
        }
        if (mem->mem_blocks[n] != NULL) {
            memcpy(out + done, mem->mem_blocks[n] + offset, chunk);
        } else {
            memset(out + done, 0, chunk);
        }
        done += chunk;
    }
    return FAULT_NONE;
}

fault_t write_mem_buf(MEM* mem, uint32_t address, size_t bytes, const void* buf) {
    if (!in_range_buf(address, bytes)) {
        return FAULT_STORE_ACCESS;
    }
    if (bytes == 0) {
        return FAULT_NONE;
    }
    address -= MEM_BASE;
    uint32_t first = address / BLOCK_SIZE;
    uint32_t last = (address + (uint32_t)(bytes - 1)) / BLOCK_SIZE;
    for (uint32_t n = first; n <= last; n++) {
        if (mem->mem_blocks[n] == NULL) {
            mem->mem_blocks[n] = calloc(1, (size_t)BLOCK_SIZE);
            if (mem->mem_blocks[n] == NULL) {
                return FAULT_OUT_OF_MEMORY;
            }
        }
    }
    const uint8_t* in = buf;
    size_t done = 0;
    while (done < bytes) {
        uint32_t addr = address + (uint32_t)done;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = addr % BLOCK_SIZE;
        size_t chunk = BLOCK_SIZE - offset;
        if (chunk > bytes - done) {
            chunk = bytes - done;
        }
        memcpy(mem->mem_blocks[n] + offset, in + done, chunk);
        done += chunk;
    }
    return FAULT_NONE;
}

void free_mem(MEM* mem) {
    for (uint32_t n = 0; n < MEM_BLOCKS; n++) {
        free(mem->mem_blocks[n]);
        mem->mem_blocks[n] = NULL;
    }
}
