#ifndef INST_H
#define INST_H

#include <stdint.h> 
#include "state.h"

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

fault_t lb(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
fault_t lh(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
fault_t lw(core *cr,  uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
fault_t lbu(core *cr,  uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);
fault_t lhu(core *cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM *mem);

//S

fault_t sb(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);
fault_t sh(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);
fault_t sw(core *cr,  uint8_t rs1, uint8_t rs2, int32_t imm, MEM *mem);

//B

fault_t beq(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
fault_t bne(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
fault_t blt(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
fault_t bge(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
fault_t bltu(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);
fault_t bgeu(core *cr, uint8_t rs1, uint8_t rs2, int32_t imm);

//J I3 U 

fault_t jal(core *cr, uint8_t rd, int32_t imm);
fault_t jalr(core *cr, uint8_t rd, uint8_t rs1, int32_t imm);
void lui(core *cr, uint8_t rd, int32_t imm);
void auipc(core *cr, uint8_t rd, int32_t imm);

#endif 
