#include <iostream>
#include <cassert>
#include <cstdint>

#include "alu.hpp"

void testADD()
{
    assert(aluExecute(ALUOperation::ADD, 10, 20) == 30);

    assert(aluExecute(ALUOperation::ADD,0xFFFFFFFFu, 1) == 0);

    assert(aluExecute(ALUOperation::ADD,0x7FFFFFFFu, 1) == 0x80000000u);

    std::cout << "ADD test passed\n";
}

void testSLT()
{
    assert(aluExecute(ALUOperation::SLT, 10, 20) == 1);

    assert(aluExecute(ALUOperation::SLT, 20, 10) == 0);

    assert(aluExecute(ALUOperation::SLT, 10, 10) == 0);

    assert(aluExecute(ALUOperation::SLT,0xFFFFFFFFu, 1) == 1);

    std::cout << "SLT test passed\n";
}

void testSUB()
{
    assert(aluExecute(ALUOperation::SUB, 20, 10) == 10);

    assert(aluExecute(ALUOperation::SUB, 0, 1) == 0xFFFFFFFFu);

    std::cout << "SUB test passed\n";
}

void testAND()
{
    assert(aluExecute(ALUOperation::AND, 0xF0, 0xCC) == 0xC0);

    std::cout << "AND test passed\n";
}

void testOR()
{
    assert(aluExecute(ALUOperation::OR, 0xF0, 0xCC) == 0xFC);

    std::cout << "OR test passed\n";
}

void testXOR()
{
    assert(aluExecute(ALUOperation::XOR, 0xF0, 0xCC) == 0x3C);

    std::cout << "XOR test passed\n";
}

void testSLTU()
{
    assert(aluExecute(ALUOperation::SLTU, 10, 20) == 1);

    assert(aluExecute(ALUOperation::SLTU, 0xFFFFFFFFu, 1) == 0);

    std::cout << "SLTU test passed\n";
}

void testSLL()
{
    assert(aluExecute(ALUOperation::SLL, 1, 4) == 16);

    assert(aluExecute(ALUOperation::SLL, 1, 31) == 0x80000000u);
    
    assert(aluExecute(ALUOperation::SLL, 1, 32) == 1);

    std::cout << "SLL test passed\n";
}

void testSRL()
{
    assert(aluExecute(ALUOperation::SRL, 0x80000000u, 1) == 0x40000000u);
    
    assert(aluExecute(ALUOperation::SRL, 0xFFFFFFFFu, 4) == 0x0FFFFFFFu);

    std:: cout<< "SRL test passed\n";
}

void testSRA()
{
    assert(aluExecute(ALUOperation::SRA, 0x80000000u, 1) == 0xC0000000u);
    
    assert(aluExecute(ALUOperation::SRA, 0xFFFFFFFFu, 4) == 0xFFFFFFFFu);

    std:: cout<< "SRA test passed\n";
}

int main(){
    testADD();
    testAND();
    testOR();
    testXOR();
    testSUB();
    testSLT();
    testSLTU();
    testSLL();
    testSRL();
    testSRA();
    
    return 0;
}