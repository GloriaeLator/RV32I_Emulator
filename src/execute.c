#include "../include/inst.h"
#include "../include/state.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define R ((uint8_t)0b0110011)
#define I1 ((uint8_t)0b0010011)
#define I2 ((uint8_t)0b0000011)
#define S ((uint8_t)0b0100011)
#define B ((uint8_t)0b1100011)
#define J ((uint8_t)0b1101111)
#define I3 ((uint8_t)0b1100111)
#define U1 ((uint8_t)0b0110111)
#define U2 ((uint8_t)0b0010111)
#define I4 ((uint8_t)0b1110011)

void init_state(core* cpu, MEM* mem) {
    memset(cpu, 0, sizeof(core));
    for (uint32_t n = 0; n < MEM_BLOCKS; n++) {
        mem->mem_blocks[n] = NULL;
    }
    mem->fault = false;
}

void fetch_inst(core* cr, MEM* mem, DECODED_INST* inst) {
    mem->fault = false;
    uint32_t instr = read_mem(mem, cr->pc, 4);
    memset(inst, 0, sizeof(DECODED_INST));

    inst->opcode = instr & 0x7F;
    inst->rd = (instr >> 7) & 0x1f;
    inst->funct3 = (instr >> 12) & 0x7;
    inst->rs1 = (instr >> 15) & 0x1f;
    inst->rs2 = (instr >> 20) & 0x1f;
    inst->funct7 = (instr >> 25) & 0x7f;

    inst->immI = (int32_t)instr >> 20;

    inst->immS = (((instr >> 7) & 0x1F) | (((instr >> 25) & 0x7F) << 5));
    if (inst->immS & 0x800) {
        inst->immS |= 0xFFFFF000;
    }

    inst->immB = ((((instr >> 8) & 0x0F) << 1) | (((instr >> 25) & 0x3F) << 5) |
                  (((instr >> 7) & 0x01) << 11) | (((instr >> 31) & 0x01) << 12));

    if (inst->immB & 0x1000) {
        inst->immB |= 0xFFFFE000;
    }
    inst->immU = instr & 0xFFFFF000;
    inst->immJ = ((((instr >> 21) & 0x3FF) << 1) | (((instr >> 20) & 0x01) << 11) |
                  (((instr >> 12) & 0xFF) << 12) | (((instr >> 31) & 0x01) << 20));
    if (inst->immJ & 0x100000) {
        inst->immJ |= 0xFFE00000;
    }
}

// return codes: 0 ok, 1 unknown opcode, 2 illegal instruction,
// 3 memory fault (bad fetch/load/store address), 23 ecall, 24 ebreak.
int exec(core* cpu, MEM* mem, DECODED_INST* inst) {
    if (mem->fault) {
        return 3;
    }
    cpu->next_pc = cpu->pc + 4;
    switch (inst->opcode) {
        case R:
            switch (inst->funct3) {
                case 0x00:
                    if (inst->funct7 == 0x00) {
                        add(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else if (inst->funct7 == 0x20) {
                        sub(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x01:
                    if (inst->funct7 == 0x00) {
                        sll(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x02:
                    if (inst->funct7 == 0x00) {
                        slt(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x03:
                    if (inst->funct7 == 0x00) {
                        sltu(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x04:
                    if (inst->funct7 == 0x00) {
                        xor_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x05:
                    if (inst->funct7 == 0x00) {
                        srl(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else if (inst->funct7 == 0x20) {
                        sra(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x06:
                    if (inst->funct7 == 0x00) {
                        or_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                case 0x07:
                    if (inst->funct7 == 0x00) {
                        and_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return 2;
                    }
                    break;
                default:
                    return 2;
            }
            break;
        case I1:
            switch (inst->funct3) {
                case 0x00:
                    addi(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x01:
                    if (inst->funct7 == 0x00) {
                        slli(cpu, inst->rd, inst->rs1, inst->immI);
                    } else {
                        return 2;
                    }
                    break;
                case 0x02:
                    slti(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x03:
                    sltiu(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x04:
                    xori(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x05:
                    if (inst->funct7 == 0x00) {
                        srli(cpu, inst->rd, inst->rs1, inst->immI);
                    } else if (inst->funct7 == 0x20) {
                        srai(cpu, inst->rd, inst->rs1, inst->immI);
                    } else {
                        return 2;
                    }
                    break;
                case 0x06:
                    ori(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x07:
                    andi(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                default:
                    return 2;
            }
            break;
        case I2:
            switch (inst->funct3) {
                case 0x0:
                    lb(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x1:
                    lh(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x2:
                    lw(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x4:
                    lbu(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x5:
                    lhu(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                default:
                    return 2;
            }
            break;
        case S:
            switch (inst->funct3) {
                case 0x0:
                    sb(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                case 0x1:
                    sh(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                case 0x2:
                    sw(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                default:
                    return 2;
            }
            break;
        case B:
            switch (inst->funct3) {
                case 0x0:
                    beq(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x1:
                    bne(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x4:
                    blt(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x5:
                    bge(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x6:
                    bltu(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x7:
                    bgeu(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                default:
                    return 2;
            }
            break;
        case J:
            jal(cpu, inst->rd, inst->immJ);
            break;
        case I3:
            if (inst->funct3 != 0x0) {
                return 2;
            }
            jalr(cpu, inst->rd, inst->rs1, inst->immI);
            break;
        case U1:
            lui(cpu, inst->rd, inst->immU);
            break;
        case U2:
            auipc(cpu, inst->rd, inst->immU);
            break;
        case I4:
            if (inst->funct3 != 0x0 || inst->rs1 != 0 || inst->rd != 0) {
                return 2;
            }
            if (inst->immI == 0x0) {
                return 23;
            }  // ecall();
            if (inst->immI == 0x1) {
                return 24;
            }  // ebreak();
            return 2;
            break;
        default:
            return 1;
    }
    if (mem->fault) {
        return 3;
    }
    cpu->x[0] = 0;
    cpu->pc = cpu->next_pc;
    return 0;
}
