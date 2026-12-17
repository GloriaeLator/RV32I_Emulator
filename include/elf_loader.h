#ifndef ELF_LOADER_H
#define ELF_LOADER_H

#include <stdint.h>

#include "mem.h"

// Loads a 32-bit little-endian RISC-V executable into mem.
// mem is cleared first (free_mem), then every PT_LOAD segment's file data is
// copied to its virtual address; the rest of each segment (.bss) reads as 0
// because it is never written. mem must already be initialised (init_state).
// On success returns 0 and stores the program's entry point in *entry.
// On failure returns 1 after printing the reason to stderr; mem may then
// hold part of the program.
int load_elf(const char* path, MEM* mem, uint32_t* entry);

#endif
