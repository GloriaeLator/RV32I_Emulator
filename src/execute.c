#include "../include/inst.h"
#include "../include/state.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define R ((uint8_t)0x33)  // 0b0110011
#define I1 ((uint8_t)0x13)  // 0b0010011
#define I2 ((uint8_t)0x03)  // 0b0000011
#define S ((uint8_t)0x23)  // 0b0100011
#define B ((uint8_t)0x63)  // 0b1100011
#define J ((uint8_t)0x6F)  // 0b1101111
#define I3 ((uint8_t)0x67)  // 0b1100111
#define U1 ((uint8_t)0x37)  // 0b0110111
#define U2 ((uint8_t)0x17)  // 0b0010111
#define I4 ((uint8_t)0x73)  // 0b1110011
#define MISC_MEM ((uint8_t)0x0F)  // 0b0001111

void init_state(core* cpu, MEM* mem) {
    memset(cpu, 0, sizeof(core));
    for (uint32_t n = 0; n < MEM_BLOCKS; n++) {
        mem->mem_blocks[n] = NULL;
    }
}

static int32_t sext(uint32_t v, unsigned bits) {
    uint32_t sign = (uint32_t)1 << (bits - 1);
    v &= (sign << 1) - 1;
    return (int32_t)((v ^ sign) - sign);
}

fault_t fetch_inst(core* cr, MEM* mem, DECODED_INST* inst) {
    uint32_t instr;
    memset(inst, 0, sizeof(DECODED_INST));
    if (read_mem(mem, cr->pc, 4, &instr) != FAULT_NONE) {
        return FAULT_FETCH_ACCESS;
    }

    inst->opcode = (uint8_t)(instr & 0x7F);
    inst->rd = (uint8_t)((instr >> 7) & 0x1F);
    inst->funct3 = (uint8_t)((instr >> 12) & 0x7);
    inst->rs1 = (uint8_t)((instr >> 15) & 0x1F);
    inst->rs2 = (uint8_t)((instr >> 20) & 0x1F);
    inst->funct7 = (uint8_t)((instr >> 25) & 0x7F);

    // Immediates are assembled as unsigned bit patterns, then sign-extended
    // from their top bit by sext().
    inst->immI = sext(instr >> 20, 12);
    inst->immS = sext(((instr >> 7) & 0x1F) | (((instr >> 25) & 0x7F) << 5), 12);
    inst->immB = sext((((instr >> 8) & 0x0F) << 1) | (((instr >> 25) & 0x3F) << 5) |
                          (((instr >> 7) & 0x01) << 11) | (((instr >> 31) & 0x01) << 12),
                      13);
    inst->immU = (int32_t)(instr & 0xFFFFF000);
    inst->immJ = sext((((instr >> 21) & 0x3FF) << 1) | (((instr >> 20) & 0x01) << 11) |
                          (((instr >> 12) & 0xFF) << 12) | (((instr >> 31) & 0x01) << 20),
                      21);
    return FAULT_NONE;
}

// executes one decoded instruction. Returns FAULT_NONE and advances pc on
// success. On a fault, pc is left on the faulting instruction and rd/memory
// are not changed (precise exceptions).
fault_t exec(core* cpu, MEM* mem, DECODED_INST* inst) {
    fault_t f = FAULT_NONE;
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
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x01:
                    if (inst->funct7 == 0x00) {
                        sll(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x02:
                    if (inst->funct7 == 0x00) {
                        slt(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x03:
                    if (inst->funct7 == 0x00) {
                        sltu(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x04:
                    if (inst->funct7 == 0x00) {
                        xor_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x05:
                    if (inst->funct7 == 0x00) {
                        srl(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else if (inst->funct7 == 0x20) {
                        sra(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x06:
                    if (inst->funct7 == 0x00) {
                        or_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x07:
                    if (inst->funct7 == 0x00) {
                        and_(cpu, inst->rd, inst->rs1, inst->rs2);
                    } else {
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                default:
                    return FAULT_ILLEGAL_INST;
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
                        return FAULT_ILLEGAL_INST;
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
                        return FAULT_ILLEGAL_INST;
                    }
                    break;
                case 0x06:
                    ori(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                case 0x07:
                    andi(cpu, inst->rd, inst->rs1, inst->immI);
                    break;
                default:
                    return FAULT_ILLEGAL_INST;
            }
            break;
        case I2:
            switch (inst->funct3) {
                case 0x0:
                    f = lb(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x1:
                    f = lh(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x2:
                    f = lw(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x4:
                    f = lbu(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                case 0x5:
                    f = lhu(cpu, inst->rd, inst->rs1, inst->immI, mem);
                    break;
                default:
                    return FAULT_ILLEGAL_INST;
            }
            break;
        case S:
            switch (inst->funct3) {
                case 0x0:
                    f = sb(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                case 0x1:
                    f = sh(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                case 0x2:
                    f = sw(cpu, inst->rs1, inst->rs2, inst->immS, mem);
                    break;
                default:
                    return FAULT_ILLEGAL_INST;
            }
            break;
        case B:
            switch (inst->funct3) {
                case 0x0:
                    f = beq(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x1:
                    f = bne(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x4:
                    f = blt(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x5:
                    f = bge(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x6:
                    f = bltu(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                case 0x7:
                    f = bgeu(cpu, inst->rs1, inst->rs2, inst->immB);
                    break;
                default:
                    return FAULT_ILLEGAL_INST;
            }
            break;
        case J:
            f = jal(cpu, inst->rd, inst->immJ);
            break;
        case I3:
            if (inst->funct3 != 0x0) {
                return FAULT_ILLEGAL_INST;
            }
            f = jalr(cpu, inst->rd, inst->rs1, inst->immI);
            break;
        case U1:
            lui(cpu, inst->rd, inst->immU);
            break;
        case U2:
            auipc(cpu, inst->rd, inst->immU);
            break;
        case MISC_MEM:
            // FENCE (funct3=0): a single in-order core needs no ordering.
            // FENCE.I (funct3=1, Zifencei): every fetch reads memory directly
            // (no instruction cache), so stores are already visible. Both are no-ops.
            if (inst->funct3 != 0x0 && inst->funct3 != 0x1) {
                return FAULT_ILLEGAL_INST;
            }
            break;
        case I4:
            if (inst->funct3 != 0x0 || inst->rs1 != 0 || inst->rd != 0) {
                return FAULT_ILLEGAL_INST;
            }
            if (inst->immI == 0x0) {
                return FAULT_ECALL;
            }  // ecall();
            if (inst->immI == 0x1) {
                return FAULT_BREAKPOINT;
            }  // ebreak();
            return FAULT_ILLEGAL_INST;
        default:
            return FAULT_ILLEGAL_INST;
    }
    if (f != FAULT_NONE) {
        return f;
    }
    cpu->x[0] = 0;
    cpu->pc = cpu->next_pc;
    return 0;
}
