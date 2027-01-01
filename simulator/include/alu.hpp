#pragma once

#include <cstdint>

enum class ALUOperation
{
    ADD,
    SUB,
    AND,
    OR,
    XOR,
    SLT,
    SLTU,
    SLL,
    SRL,
    SRA
};

std::uint32_t aluExecute(
    ALUOperation operation,
    std::uint32_t a,
    std::uint32_t b
);