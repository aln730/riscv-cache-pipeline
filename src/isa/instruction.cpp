#include "instruction.hpp"
#include <sstream>

std::string Instruction::to_string() const {
    std::ostringstream oss;
    oss << "Opcode=" << static_cast<int>(opcode);
    if (rd)  oss << " rd=x" << +*rd;
    if (rs1) oss << " rs1=x" << +*rs1;
    if (rs2) oss << " rs2=x" << +*rs2;
    if (imm) oss << " imm=" << *imm;
    return oss.str();
}
