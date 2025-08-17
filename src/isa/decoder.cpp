#include "decoder.hpp"


Instruction decode(uint32_t inst_word) {
    uint8_t opcode = inst_word & 0x7f;
    uint8_t rd     = (inst_word >> 7) & 0x1f;
    uint8_t funct3 = (inst_word >> 12) & 0x07;
    uint8_t rs1    = (inst_word >> 15) & 0x1f;
    uint8_t rs2    = (inst_word >> 20) & 0x1f;
    uint8_t funct7 = (inst_word >> 25) & 0x7f;

    Instruction inst{Opcode::INVALID, {}, {}, {}, {}};

    switch (opcode) {
        case 0x33: // R-type
            if (funct3 == 0x0 && funct7 == 0x00) inst.opcode = Opcode::ADD;
            else if (funct3 == 0x0 && funct7 == 0x20) inst.opcode = Opcode::SUB;
            else if (funct3 == 0x7 && funct7 == 0x00) inst.opcode = Opcode::AND;
            else if (funct3 == 0x6 && funct7 == 0x00) inst.opcode = Opcode::OR;
            else if (funct3 == 0x2 && funct7 == 0x00) inst.opcode = Opcode::SLT;
            inst.rd = rd; inst.rs1 = rs1; inst.rs2 = rs2;
            break;

        case 0x13: // I-type
            if (funct3 == 0x0) inst.opcode = Opcode::ADDI;
            else if (funct3 == 0x6) inst.opcode = Opcode::ORI;
            else if (funct3 == 0x7) inst.opcode = Opcode::ANDI;
            inst.rd = rd; inst.rs1 = rs1;
            inst.imm = static_cast<int32_t>(inst_word) >> 20; // sign-extend
            break;

        case 0x03: // Loads
            if (funct3 == 0x2) inst.opcode = Opcode::LW;
            inst.rd = rd; inst.rs1 = rs1;
            inst.imm = static_cast<int32_t>(inst_word) >> 20;
            break;

        case 0x23: // Stores
            if (funct3 == 0x2) inst.opcode = Opcode::SW;
            inst.rs1 = rs1; inst.rs2 = rs2;
            inst.imm = ((inst_word >> 7) & 0x1f) | (((int32_t)inst_word >> 20) & ~0x1f);
            break;

        case 0x63: // Branches
            if (funct3 == 0x0) inst.opcode = Opcode::BEQ;
            else if (funct3 == 0x1) inst.opcode = Opcode::BNE;
            inst.rs1 = rs1; inst.rs2 = rs2;
            inst.imm = (((inst_word >> 7) & 0x1) << 11) |
                       (((inst_word >> 8) & 0xf) << 1) |
                       (((inst_word >> 25) & 0x3f) << 5) |
                       (((inst_word >> 31) & 0x1) << 12);
            break;

        default:
            inst.opcode = Opcode::INVALID;
    }
    return inst;
}

std::vector<Instruction> load_program(const std::vector<uint32_t>& binary) {
    std::vector<Instruction> program;
    for (auto word : binary) {
        program.push_back(decode(word));
    }
    return program;
}
