#ifndef IO_H
#define  IO_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "state.h"

#define MAX_LINE 256

void load(CPU *cpu, MEM *mem,const char *arg);
void emulate(CPU *cpu, MEM *mem,const char *arg);
void run(CPU *cpu, MEM *mem);
void step(CPU *cpu, MEM *mem);
void cont(CPU *cpu, MEM *mem, int skip_count);
void set_break(CPU *cpu, MEM *mem,uint16_t addr);
void unbreak(CPU *cpu, MEM *mem,uint16_t addr);
void regs(CPU *cpu, MEM *mem);
void mem(CPU *cpu, MEM *mem, uint16_t start, uint16_t len);

int parse_io(CPU *cpu, MEM *mem);
 
#endif