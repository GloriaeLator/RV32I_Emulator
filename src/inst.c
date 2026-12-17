#include "../include/inst.h"

#include "../include/mem.h"
#include "../include/state.h"

#include <stdbool.h>
#include <stdint.h>

// R

void add(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] + cr->x[rs2];
}

void sub(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] - cr->x[rs2];
}

void xor_(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] ^ cr->x[rs2];
}

void or_(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] | cr->x[rs2];
}

void and_(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] & cr->x[rs2];
}

void sll(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = cr->x[rs1] << (cr->x[rs2] & 0x1F);
}

void srl(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = (uint32_t)cr->x[rs1] >> (cr->x[rs2] & 0x1F);
}

void sra(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = (uint32_t)((int32_t)cr->x[rs1] >> (cr->x[rs2] & 0x1F));
}

void slt(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = ((int32_t)cr->x[rs1] < (int32_t)cr->x[rs2]) ? 1 : 0;
}

void sltu(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = ((uint32_t)cr->x[rs1] < (uint32_t)cr->x[rs2]) ? 1 : 0;
}

// I1

void addi(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] + (uint32_t)imm;
}

void xori(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] ^ (uint32_t)imm;
}

void ori(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] | (uint32_t)imm;
}

void andi(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] & (uint32_t)imm;
}

void slli(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] << (imm & 0x1F);
}

void srli(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = (uint32_t)cr->x[rs1] >> (imm & 0x1F);
}

void srai(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = (uint32_t)((int32_t)cr->x[rs1] >> (imm & 0x1F));
}

void slti(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = ((int32_t)cr->x[rs1] < (int32_t)imm) ? 1 : 0;
}

void sltiu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = ((uint32_t)cr->x[rs1] < (uint32_t)imm) ? 1 : 0;
}

// I2

fault_t lb(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + (uint32_t)imm, 1, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint32_t)(int32_t)(int8_t)v;
    }
    return f;
}

fault_t lh(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + (uint32_t)imm, 2, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint32_t)(int32_t)(int16_t)v;
    }
    return f;
}

fault_t lw(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + (uint32_t)imm, 4, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = v;
    }
    return f;
}

fault_t lbu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + (uint32_t)imm, 1, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint8_t)v;
    }
    return f;
}

fault_t lhu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + (uint32_t)imm, 2, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint16_t)v;
    }
    return f;
}

// S

fault_t sb(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + (uint32_t)imm, cr->x[rs2], 1);
}

fault_t sh(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + (uint32_t)imm, cr->x[rs2], 2);
}

fault_t sw(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + (uint32_t)imm, cr->x[rs2], 4);
}

// B / J

static fault_t jump_to(core* cr, uint32_t target) {
    if (target & 0x3) {
        return FAULT_FETCH_MISALIGNED;
    }
    cr->next_pc = target;
    return FAULT_NONE;
}

static fault_t branch_if(core* cr, bool taken, int32_t imm) {
    return taken ? jump_to(cr, cr->pc + (uint32_t)imm) : FAULT_NONE;
}

fault_t beq(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, cr->x[rs1] == cr->x[rs2], imm);
}

fault_t bne(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, cr->x[rs1] != cr->x[rs2], imm);
}

fault_t blt(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, (int32_t)cr->x[rs1] < (int32_t)cr->x[rs2], imm);
}

fault_t bge(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, (int32_t)cr->x[rs1] >= (int32_t)cr->x[rs2], imm);
}

fault_t bltu(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, cr->x[rs1] < cr->x[rs2], imm);
}

fault_t bgeu(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    return branch_if(cr, cr->x[rs1] >= cr->x[rs2], imm);
}

// I3 U

fault_t jal(core* cr, uint8_t rd, int32_t imm) {
    fault_t f = jump_to(cr, cr->pc + (uint32_t)imm);
    if (f == FAULT_NONE) {
        cr->x[rd] = cr->pc + 4;
    }
    return f;
}

fault_t jalr(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    fault_t f = jump_to(cr, (cr->x[rs1] + (uint32_t)imm) & ~(uint32_t)1);
    if (f == FAULT_NONE) {
        cr->x[rd] = cr->pc + 4;
    }
    return f;
}

void lui(core* cr, uint8_t rd, int32_t imm) {
    cr->x[rd] = (uint32_t)imm;
}

void auipc(core* cr, uint8_t rd, int32_t imm) {
    cr->x[rd] = cr->pc + (uint32_t)imm;
}
