#include <iostream>
#include <array>
#include <cstdint>

#include "cpu.hpp"

int main()
{
    CPU cpu;

    const std::array<std::uint32_t, 3> program
    {
        0x00A00293,  // ADDI x5, x0, 10
        0x01400313,  // ADDI x6, x0, 20
        0x006283B3   // ADD  x7, x5, x6
    };

    std::cout << "Starting CPU simulation\n\n";

    for (const auto instruction : program)
    {
        std::cout << "Current PC: " << cpu.getPC() << '\n';

        std::cout << "Instruction: 0x"
                  << std::hex << instruction
                  << std::dec << '\n';

        cpu.execute(instruction);

        std::cout << "x5: " << cpu.readRegister(5) << '\n';
        std::cout << "x6: " << cpu.readRegister(6) << '\n';
        std::cout << "x7: " << cpu.readRegister(7) << '\n';

        std::cout << "Next PC: " << cpu.getPC() << '\n';

        std::cout << "-----------------------\n";
    }

    return 0;
}