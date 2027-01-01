#include<iostream>
#include<bitset>
#include<cstdint>
#include<string>

#include "decoder.hpp"

using namespace std;

int main(){
    uint32_t instruction {0x026283B3};

    const DecodedInstruction decoded = decode(instruction);

    const auto opcode = instruction & 0x7Fu;

    cout << "Decimal : "<< instruction<<endl;
    cout << "Binary : "<< bitset<32>(instruction)<<endl;
    cout << "Hexadecimal : "<<hex<<instruction<<endl;
    cout << dec;

    if(decoded.operation != Operation::INVALID){
        cout <<"Decoded Instruction : "<<operationToString(decoded.operation)<< " x"<<decoded.rd<<", x"<< decoded.rs1<<", ";
        if(opcode == 0x13)cout<<decoded.immediate;
        else if(opcode == 0x33)cout << "x" << decoded.rs2;
        cout << endl;
    }
    else{
        cout << "Unsupported instruction\n";
    }
    return 0;
}