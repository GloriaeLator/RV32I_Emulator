#ifndef IO_H
#define  IO_H

#include "state.h"

#define MAX_LINE 256

void load(core *cpu, MEM *mem,const char *arg);
void emulate(core *cpu, MEM *mem,const char *arg);
void run(core *cpu, MEM *mem);
void step(core *cpu, MEM *mem);
void cont(core *cpu, MEM *mem, int skip_count);
void set_break(core *cpu, MEM *mem,uint16_t addr);
void unbreak(core *cpu, MEM *mem,uint16_t addr);
void regs(core *cpu, MEM *mem);
void mem(core *cpu, MEM *mem, uint16_t start, uint16_t len);

int parse_io(core *cpu, MEM *mem);
 
#endif
