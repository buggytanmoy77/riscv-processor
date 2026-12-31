#include<iostream>
#include<bitset>
#include<cstdint>
#include<string>

using namespace std;

int main(){
    uint32_t instruction {0xFF600293};
    cout << "Decimal : "<< instruction<<endl;
    cout << "Binary : "<< bitset<32>(instruction)<<endl;
    cout << "Hexadecimal : "<<hex<<instruction<<endl;
    
    auto opcode = instruction & 0x7Fu;
    auto rd = (instruction>>7) & 0x1Fu;
    auto funct3 = (instruction>>12) & 0x07u;
    auto rs1 = (instruction>>15) & 0x1Fu;
    auto rs2 = (instruction>>20) & 0x1Fu;
    auto funct7 = (instruction>>25);
    auto imm = (instruction>>20);
    
    
    cout << dec;

    cout << "Opcode : " << opcode << '\n';
    cout << "rd     : " << rd << '\n';
    cout << "funct3 : " << funct3 << '\n';
    cout << "rs1    : " << rs1 << '\n';
    cout << "imm    : " << imm << '\n';

    int32_t signedImm;
    if((imm>>11)&1u){
        signedImm = static_cast<int32_t>(0xFFFFF000 | imm);
    }
    else{
        signedImm = static_cast<int32_t>(imm);
    }

    string mnemonic;
    switch(opcode)
    {
        case 0x13:
        {
            switch(funct3)
            {
                case 0x0:
                    mnemonic = "ADDI";
                    break;
                case 0x2:
                    mnemonic = "SLTI";
                    break;
                case 0x3:
                    mnemonic = "SLTIU";
                    break;
                case 0x4:
                    mnemonic = "XORI";
                    break;
                case 0x6:
                    mnemonic = "ORI";
                    break;
                case 0x7:
                    mnemonic = "ANDI";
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
                    if(funct7 == 0x00)mnemonic = "ADD";
                    else if(funct7 == 0x20)mnemonic = "SUB";
                    break;
                case 0x1:
                    if(funct7 == 0x00)mnemonic = "SLL";
                    break;
                case 0x2:
                    if(funct7 == 0x00)mnemonic = "SLT";
                    break;
                case 0x3:
                    if(funct7 == 0x00)mnemonic = "SLTU";
                    break;
                case 0x4:
                    if(funct7 == 0x00)mnemonic = "XOR";
                    break;
                case 0x5:
                    if(funct7 == 0x00)mnemonic = "SRL";
                    else if(funct7 == 0x20)mnemonic = "SRA";
                    break;
                case 0x6:
                    if(funct7 == 0x00)mnemonic = "OR";
                    break;
                case 0x7:
                    if(funct7 == 0x00)mnemonic = "AND";
                    break;
                default:
                    break;
            }
            break;
        }
        default:
            break;
    }    

    if(!mnemonic.empty()){
        cout <<"Decoded Instruction : "<<mnemonic<< " x"<<rd<<", x"<< rs1<<", ";
        if(opcode == 0x13)cout<<signedImm;
        else if(opcode == 0x33)cout << "x" << rs2;
        cout << endl;
    }
    else{
        cout << "Unsupported instruction\n";
    }
    
    

    return 0;
}