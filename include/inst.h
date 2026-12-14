#ifndef INST_H
#define INST_H

#include <stdint.h> 
#include "state.h"
//Mem

uint32_t read_mem(MEM *mem, uint32_t addr, size_t bytes);
void write_mem(MEM *mem, uint32_t addr, uint32_t value ,size_t bytes);
void free_mem(MEM *mem);

//R

void add(core* , uint8_t rd, uint8_t rs1, uint8_t rs2);
void sub(core *, uint8_t rd, uint8_t rs1, uint8_t rs2);
void xor_(core *, uint8_t rd, uint8_t rs1, uint8_t rs2);
void or_(core *, uint8_t rd, uint8_t rs1, uint8_t rs2);
void and_(core *, uint8_t rd, uint8_t rs1, uint8_t rs2);
void sll(core *cr, uint8_t rd, uint8_t rs1, uint8_t rs2);
void srl(core *cr, uint8_t rd, uint8_t rs1, uint8_t rs2);
void sra(core *cr, uint8_t rd, uint8_t rs1, uint8_t rs2);
void slt(core *cr, uint8_t rd, uint8_t rs1, uint8_t rs2);
void sltu(core *cr, uint8_t rd, uint8_t rs1, uint8_t rs2);

//I1

void addi(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void xori(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void ori(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void andi(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void slli(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void srli(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void srai(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void slti(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void sltiu(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);

//I2

void lb(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
void lh(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
void lw(core *cr,  uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
void lbu(core *cr,  uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
void lhu(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);

//S

void sb(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);
void sh(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);
void sw(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);

//B

void beq(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
void bne(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
void blt(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
void bge(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
void bltu(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
void bgeu(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);

//J I3 U 

void jal(core *cr, uint8_t rd, int32_t imm);
void jalr(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void lui(core *cr, uint8_t rd, int32_t imm);
void auipc(core *cr, uint8_t rd, int32_t imm);

#endif 
