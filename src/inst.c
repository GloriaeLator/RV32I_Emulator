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
    cr->x[rd] = (int32_t)cr->x[rs1] >> (cr->x[rs2] & 0x1F);
}

void slt(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = ((int32_t)cr->x[rs1] < (int32_t)cr->x[rs2]) ? 1 : 0;
}

void sltu(core* cr, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    cr->x[rd] = ((uint32_t)cr->x[rs1] < (uint32_t)cr->x[rs2]) ? 1 : 0;
}

// I1

void addi(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] + imm;
}

void xori(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] ^ imm;
}

void ori(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] | imm;
}

void andi(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] & imm;
}

void slli(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = cr->x[rs1] << (imm & 0x1F);
}

void srli(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = (uint32_t)cr->x[rs1] >> (imm & 0x1F);
}

void srai(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->x[rd] = (int32_t)cr->x[rs1] >> (imm & 0x1F);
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
    fault_t f = read_mem(mem, cr->x[rs1] + imm, 1, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint32_t)(int32_t)(int8_t)v;
    }
    return f;
}

fault_t lh(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + imm, 2, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint32_t)(int32_t)(int16_t)v;
    }
    return f;
}

fault_t lw(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + imm, 4, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = v;
    }
    return f;
}

fault_t lbu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + imm, 1, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint8_t)v;
    }
    return f;
}

fault_t lhu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v;
    fault_t f = read_mem(mem, cr->x[rs1] + imm, 2, &v);
    if (f == FAULT_NONE) {
        cr->x[rd] = (uint16_t)v;
    }
    return f;
}

// S

fault_t sb(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 1);
}

fault_t sh(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 2);
}

fault_t sw(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    return write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 4);
}

// B

void beq(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if (cr->x[rs1] == cr->x[rs2]) {
        cr->next_pc = cr->pc + imm;
    }
}

void bne(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if (cr->x[rs1] != cr->x[rs2])
        cr->next_pc = cr->pc + imm;
}

void blt(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if ((int32_t)cr->x[rs1] < (int32_t)cr->x[rs2]) {
        cr->next_pc = cr->pc + imm;
    }
}

void bge(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if ((int32_t)cr->x[rs1] >= (int32_t)cr->x[rs2]) {
        cr->next_pc = cr->pc + imm;
    }
}

void bltu(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if ((uint32_t)cr->x[rs1] < (uint32_t)cr->x[rs2]) {
        cr->next_pc = cr->pc + imm;
    }
}

void bgeu(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm) {
    if ((uint32_t)cr->x[rs1] >= (uint32_t)cr->x[rs2]) {
        cr->next_pc = cr->pc + imm;
    }
}

// J I3 U

void jal(core* cr, uint8_t rd, int32_t imm) {
    cr->x[rd] = cr->pc + 4;
    cr->next_pc = cr->pc + imm;
}

void jalr(core* cr, uint8_t rd, uint8_t rs1, int32_t imm) {
    cr->next_pc = (cr->x[rs1] + imm) & ~1;
    cr->x[rd] = cr->pc + 4;
}

void lui(core* cr, uint8_t rd, int32_t imm) {
    cr->x[rd] = imm;
}

void auipc(core* cr, uint8_t rd, int32_t imm) {
    cr->x[rd] = cr->pc + imm;
}
