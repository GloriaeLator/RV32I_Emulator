#ifndef FAULT_H
#define FAULT_H

typedef enum {
    FAULT_NONE = 0,
    FAULT_FETCH_MISALIGNED,  // not raised yet: branch/jump to a non-4-aligned target
    FAULT_FETCH_ACCESS,      // instruction fetch from an invalid address
    FAULT_ILLEGAL_INST,      // unknown opcode or bad funct3/funct7 encoding
    FAULT_BREAKPOINT,        // EBREAK
    FAULT_LOAD_ACCESS,       // load from an invalid address
    FAULT_STORE_ACCESS,      // store to an invalid address
    FAULT_ECALL,             // ECALL
    FAULT_OUT_OF_MEMORY,     // host side: calloc failed while backing guest memory
} fault_t;

static inline const char* fault_name(fault_t f) {
    switch (f) {
        case FAULT_NONE:             return "none";
        case FAULT_FETCH_MISALIGNED: return "instruction address misaligned";
        case FAULT_FETCH_ACCESS:     return "instruction access fault";
        case FAULT_ILLEGAL_INST:     return "illegal instruction";
        case FAULT_BREAKPOINT:       return "breakpoint";
        case FAULT_LOAD_ACCESS:      return "load access fault";
        case FAULT_STORE_ACCESS:     return "store access fault";
        case FAULT_ECALL:            return "environment call";
        case FAULT_OUT_OF_MEMORY:    return "host out of memory";
    }
    return "unknown fault";
}

#endif
