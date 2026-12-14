#include "../include/inst.h"

#include "../include/state.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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


void lb(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v = read_mem(mem, cr->x[rs1] + imm, 1);
    if (!mem->fault) {
        cr->x[rd] = (uint32_t)(int32_t)(int8_t)v;
    }
}

void lh(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v = read_mem(mem, cr->x[rs1] + imm, 2);
    if (!mem->fault) {
        cr->x[rd] = (uint32_t)(int32_t)(int16_t)v;
    }
}

void lw(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v = read_mem(mem, cr->x[rs1] + imm, 4);
    if (!mem->fault) {
        cr->x[rd] = v;
    }
}

void lbu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v = read_mem(mem, cr->x[rs1] + imm, 1);
    if (!mem->fault) {
        cr->x[rd] = (uint8_t)v;
    }
}

void lhu(core* cr, uint8_t rd, uint8_t rs1, int32_t imm, MEM* mem) {
    uint32_t v = read_mem(mem, cr->x[rs1] + imm, 2);
    if (!mem->fault) {
        cr->x[rd] = (uint16_t)v;
    }
}

// S

void sb(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 1);
}

void sh(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 2);
}

void sw(core* cr, uint8_t rs1, uint8_t rs2, int32_t imm, MEM* mem) {
    write_mem(mem, cr->x[rs1] + imm, cr->x[rs2], 4);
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

// Mem

static bool in_range(uint32_t address, size_t bytes) {
    return bytes >= 1 && bytes <= 4 &&
           (uint64_t)address + bytes <= (uint64_t)BLOCK_SIZE * MEM_BLOCKS;
}

uint32_t read_mem(MEM* mem, uint32_t address, size_t bytes) {
    if (!in_range(address, bytes)) {
        mem->fault = true;
        return 0;
    }
    uint32_t bytevalue = 0;
    for (size_t i = 0; i < bytes; i++) {
        uint32_t addr = address + i;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = (addr % BLOCK_SIZE);
        uint8_t b = 0;
        if (mem->mem_blocks[n] != NULL) {
            b = *(mem->mem_blocks[n] + offset);
        }
        bytevalue |= ((uint32_t)b << (8 * i));
    }
    return bytevalue;
}

void write_mem(MEM* mem, uint32_t address, uint32_t value, size_t bytes) {
    if (!in_range(address, bytes)) {
        mem->fault = true;
        return;
    }
    for (size_t i = 0; i < bytes; i++) {
        uint32_t n = (address + i) / BLOCK_SIZE;
        if (mem->mem_blocks[n] == NULL) {
            mem->mem_blocks[n] = calloc(1, BLOCK_SIZE);
            if (mem->mem_blocks[n] == NULL) {
                mem->fault = true;
                return;
            }
        }
    }
    for (size_t i = 0; i < bytes; i++) {
        uint32_t addr = address + i;
        uint32_t n = addr / BLOCK_SIZE;
        uint32_t offset = (addr % BLOCK_SIZE);
        *(mem->mem_blocks[n] + offset) = (uint8_t)((value >> (8 * i)) & 0xFF);
    }
}

void free_mem(MEM* mem) {
    for (uint32_t n = 0; n < MEM_BLOCKS; n++) {
        free(mem->mem_blocks[n]);
        mem->mem_blocks[n] = NULL;
    }
}
