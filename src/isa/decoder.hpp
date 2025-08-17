#pragma once
#include "instruction.hpp"
#include <vector>

Instruction decode(uint32_t inst_word);

std::vector<Instruction> load_program(const std::vector<uint32_t>& binary);
