#include "cpu.hpp"
#include "decoder.hpp"
#include "alu.hpp"

#include <stdexcept>

std::uint32_t CPU::getPC() const
{
    return pc_;
}

void CPU::setPC(std::uint32_t address)
{
    pc_ = address;
}

void CPU::advancePC()
{
    pc_+=4;
}

std::uint32_t CPU::readRegister(std::uint32_t index) const
{
    return registers_.read(index);
}

void CPU::writeRegister(std::uint32_t index,std::uint32_t value)
{
    registers_.write(index,value);
}

void CPU::reset()
{
    pc_ = 0;
    registers_.reset();
}

void CPU::execute(std::uint32_t instruction)
{
    const auto decoded = decode(instruction);

    const auto a = registers_.read(decoded.rs1);

    std::uint32_t b {};
    ALUOperation aluOp {};

    switch (decoded.operation)
    {
        case Operation::ADDI:
            aluOp = ALUOperation::ADD;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;

        case Operation::SLTI:
            aluOp = ALUOperation::SLT;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;

        case Operation::SLTIU:
            aluOp = ALUOperation::SLTU;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;

        case Operation::XORI:
            aluOp = ALUOperation::XOR;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;

        case Operation::ORI:
            aluOp = ALUOperation::OR;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;
        
        case Operation::ANDI:
            aluOp = ALUOperation::AND;
            b = static_cast<std::uint32_t>(decoded.immediate);
            break;

        case Operation::ADD:
            aluOp = ALUOperation::ADD;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::SUB:
            aluOp = ALUOperation::SUB;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::SLL:
            aluOp = ALUOperation::SLL;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::SLT:
            aluOp = ALUOperation::SLT;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::SLTU:
            aluOp = ALUOperation::SLTU;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::XOR:
            aluOp = ALUOperation::XOR;
            b = registers_.read(decoded.rs2);
            break;
        
        case Operation::SRL:
            aluOp = ALUOperation::SRL;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::SRA:
            aluOp = ALUOperation::SRA;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::OR:
            aluOp = ALUOperation::OR;
            b = registers_.read(decoded.rs2);
            break;

        case Operation::AND:
            aluOp = ALUOperation::AND;
            b = registers_.read(decoded.rs2);
            break;
            
        default:
            throw std::invalid_argument(
                "Unsupported CPU instruction"
            );
    }

    const auto result = aluExecute(aluOp, a, b);

    registers_.write(decoded.rd, result);

    advancePC();
}