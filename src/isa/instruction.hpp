#pragma once
#include <cstdint>
#include <optional>
#include <string>

enum class Opcode {
    // R-type
    ADD, SUB, AND, OR, SLT,
    // I-type
    ADDI, ORI, ANDI,
    // Loads/Stores
    LW, SW,
    // Branches
    BEQ, BNE,
    // Misc
    NOP, INVALID
};

struct Instruction {
    Opcode opcode;
    std::optional<uint8_t> rd;   // dest reg
    std::optional<uint8_t> rs1;  // src reg 1
    std::optional<uint8_t> rs2;  // src reg 2
    std::optional<int32_t> imm;

    std::string to_string() const;
};
