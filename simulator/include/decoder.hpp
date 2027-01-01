#pragma once

#include<cstdint>
#include<string>

enum class Operation
{
    INVALID,

    ADDI,
    SLTI,
    SLTIU,
    XORI,
    ORI,
    ANDI,

    ADD,
    SUB,
    SLL,
    SLT,
    SLTU,
    XOR,
    SRL,
    SRA,
    OR,
    AND
};

struct DecodedInstruction
{
    Operation operation {Operation::INVALID};

    std::uint32_t rd {};
    std::uint32_t rs1 {};
    std::uint32_t rs2 {};

    std::int32_t immediate {};
};

DecodedInstruction decode(std::uint32_t instruction);

std::string operationToString(Operation operation);
