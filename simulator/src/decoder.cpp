#include "decoder.hpp"

using namespace std;

string operationToString(Operation operation)
{
    switch (operation)
    {
        case Operation::ADDI:
            return "ADDI";

        case Operation::SLTI:
            return "SLTI";

        case Operation::SLTIU:
            return "SLTIU";

        case Operation::XORI:
            return "XORI";

        case Operation::ORI:
            return "ORI";

        case Operation::ANDI:
            return "ANDI";

        case Operation::ADD:
            return "ADD";

        case Operation::SUB:
            return "SUB";

        case Operation::SLL:
            return "SLL";
        
        case Operation::SLT:
            return "SLT";

        case Operation::SLTU:
            return "SLTU";

        case Operation::XOR:
            return "XOR";

        case Operation::SRL:
            return "SRL";

        case Operation::SRA:
            return "SRA";

        case Operation::OR:
            return "OR";

        case Operation::AND:
            return "AND";

        default:
            return "INVALID";
    }
}

DecodedInstruction decode(std::uint32_t instruction)
{
    DecodedInstruction decoded {};

    // Field extraction
    auto opcode = instruction & 0x7Fu;
    auto funct3 = (instruction>>12) & 0x07u;
    auto funct7 = (instruction>>25);
    auto imm = (instruction>>20);
    
    decoded.rd = (instruction >> 7) & 0x1Fu;
    decoded.rs1 = (instruction >> 15) & 0x1Fu;
    decoded.rs2 = (instruction >> 20) & 0x1Fu;    

    // Sign extension
    if((imm>>11)&1u){
        decoded.immediate = static_cast<int32_t>(0xFFFFF000 | imm);
    }
    else{
        decoded.immediate = static_cast<int32_t>(imm);
    }

    // Instruction identification
    switch(opcode)
    {
        case 0x13:
        {
            switch(funct3)
            {
                case 0x0:
                    decoded.operation = Operation::ADDI;
                    break;
                case 0x2:
                    decoded.operation = Operation::SLTI;
                    break;
                case 0x3:
                    decoded.operation = Operation::SLTIU;
                    break;
                case 0x4:
                    decoded.operation = Operation::XORI;
                    break;
                case 0x6:
                    decoded.operation = Operation::ORI;
                    break;
                case 0x7:
                    decoded.operation = Operation::ANDI;
                    break;
                default:
                    break;
            }
            break;
        }
        case 0x33:
        {
            switch(funct3)
            {
                case 0x0:
                    if(funct7 == 0x00)decoded.operation = Operation::ADD;
                    else if(funct7 == 0x20)decoded.operation = Operation::SUB;
                    break;
                case 0x1:
                    if(funct7 == 0x00)decoded.operation = Operation::SLL;
                    break;
                case 0x2:
                    if(funct7 == 0x00)decoded.operation = Operation::SLT;
                    break;
                case 0x3:
                    if(funct7 == 0x00)decoded.operation = Operation::SLTU;
                    break;
                case 0x4:
                    if(funct7 == 0x00)decoded.operation = Operation::XOR;
                    break;
                case 0x5:
                    if(funct7 == 0x00)decoded.operation = Operation::SRL;
                    else if(funct7 == 0x20)decoded.operation = Operation::SRA;
                    break;
                case 0x6:
                    if(funct7 == 0x00)decoded.operation = Operation::OR;
                    break;
                case 0x7:
                    if(funct7 == 0x00)decoded.operation = Operation::AND;
                    break;
                default:
                    break;
            }
            break;
        }
        default:
            break;
    }    

    return decoded;
}
