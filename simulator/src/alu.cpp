#include "alu.hpp"
#include <stdexcept>

std::uint32_t aluExecute(
    ALUOperation operation,
    std::uint32_t a,
    std::uint32_t b)
{
    switch (operation)
    {
        case ALUOperation::ADD:
            return a + b;
        case ALUOperation::SUB:
            return a - b;
        case ALUOperation::AND:
            return a & b;
        case ALUOperation::OR:
            return a | b;
        case ALUOperation::XOR:
            return a ^ b;
        case ALUOperation::SLT:
            return static_cast<std::int32_t>(a) < static_cast<std::int32_t>(b);
        case ALUOperation::SLTU:
            return a < b;
        case ALUOperation::SLL:
            return a << (b & 0x1Fu);
        case ALUOperation::SRL:
            return a >> (b & 0x1Fu);
        case ALUOperation::SRA:
            return static_cast<std::uint32_t>(static_cast<std::int32_t>(a) >> (b & 0x1Fu));
        default:
            throw std::invalid_argument(
                "Invalid ALU operation"
            );
    }
}