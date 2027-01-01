#include <iostream>
#include <cassert>
#include "decoder.hpp"

void testADDI()
{
    const auto decoded = decode(0x00A00293);

    assert(decoded.operation == Operation::ADDI);
    assert(decoded.rd == 5);
    assert(decoded.rs1 == 0);
    assert(decoded.immediate == 10);

    std::cout << "ADDI test passed\n";
}

void testADD()
{
    const auto decoded = decode(0x006283B3);

    assert(decoded.operation == Operation::ADD);
    assert(decoded.rd == 7);
    assert(decoded.rs1 == 5);
    assert(decoded.rs2 == 6);

    std::cout << "ADD test passed\n";
}

void testSUB()
{
    const auto decoded = decode(0x406283B3);

    assert(decoded.operation == Operation::SUB);
    assert(decoded.rd == 7);
    assert(decoded.rs1 == 5);
    assert(decoded.rs2 == 6);

    std::cout << "SUB test passed\n";
}

void testNegativeImmediate()
{
    const auto decoded = decode(0xFF600293);

    assert(decoded.operation == Operation::ADDI);
    assert(decoded.rd == 5);
    assert(decoded.rs1 == 0);
    assert(decoded.immediate == -10);

    std::cout << "Negative Immediate test passed\n";
}

void testMinimumImmediate()
{
    const auto decoded = decode(0x80000293);

    assert(decoded.operation == Operation::ADDI);
    assert(decoded.rd == 5);
    assert(decoded.rs1 == 0);
    assert(decoded.immediate == -2048);

    std::cout << "Minimum Immediate test passed\n";
}

void testMaximumImmediate()
{
    const auto decoded = decode(0x7FF00293);

    assert(decoded.operation == Operation::ADDI);
    assert(decoded.rd == 5);
    assert(decoded.rs1 == 0);
    assert(decoded.immediate == 2047);

    std::cout << "Maximum Immediate test passed\n";
}

void testInvalidInstruction()
{
    const auto decoded = decode(0x026283B3);

    assert(decoded.operation == Operation::INVALID);

    std::cout << "Invalid Instruction test passed\n";
}

int main()
{
    testADDI();
    testADD();
    testSUB();
    testNegativeImmediate();
    testMinimumImmediate();
    testMaximumImmediate();
    testInvalidInstruction();
    return 0;
}