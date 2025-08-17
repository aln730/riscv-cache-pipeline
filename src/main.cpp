#include "isa/decoder.hpp"
#include <iostream>

int main() {
    uint32_t add_inst  = (0x00 << 25) | (3 << 20) | (2 << 15) | (0x0 << 12) | (1 << 7) | 0x33;
    uint32_t addi_inst = (10 << 20) | (1 << 15) | (0x0 << 12) | (4 << 7) | 0x13;

    std::vector<uint32_t> binary = {add_inst, addi_inst};
    auto program = load_program(binary);

    for (auto& inst : program) {
        std::cout << inst.to_string() << "\n";
    }
}
