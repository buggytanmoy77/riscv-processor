#include <iostream>
#include <cassert>
#include <cstdint>
#include <stdexcept>

#include "cpu.hpp"

void testArithmeticProgram()
{
    CPU cpu;

    cpu.execute(0x00A00293);
    assert(cpu.readRegister(5) == 10);
    assert(cpu.getPC() == 4);

    cpu.execute(0x01400313);
    assert(cpu.readRegister(6) == 20);
    assert(cpu.getPC() == 8);

    cpu.execute(0x006283B3);
    assert(cpu.readRegister(7) == 30);
    assert(cpu.getPC() == 12);

    std::cout << "Arithmetic program test passed\n";
}

void testNegativeImmediate()
{
    CPU cpu;

    cpu.execute(0xFF600293);
    assert(cpu.readRegister(5) == 0xFFFFFFF6u);
    assert(cpu.getPC() == 4);

    std::cout << "Negative Immediate test passed\n";
}

void testZeroRegisterProtection()
{
    CPU cpu;

    cpu.execute(0x06400013);
    assert(cpu.readRegister(0) == 0);
    assert(cpu.getPC() == 4);

    std::cout << "Zero Register protection test passed\n";
}

void testRegisterDependency()
{
    CPU cpu;

    cpu.execute(0x00A00293);
    assert(cpu.readRegister(5) == 10);

    cpu.execute(0x00528293);
    assert(cpu.readRegister(5) == 15);

    std::cout << "Register Dependency test passed\n";
}

void testSubstraction()
{
    CPU cpu;

    cpu.execute(0x00A00293);
    assert(cpu.readRegister(5) == 10);

    cpu.execute(0x01400313);
    assert(cpu.readRegister(6) == 20);

    cpu.execute(0x406283B3);
    assert(cpu.readRegister(7) == 0xFFFFFFF6u);
}

void testUnsupportedInstructionProtection()
{
    CPU cpu;
    bool exceptionThrown{false};

    try{
        cpu.execute(0x026283B3);
    }
    catch(const std::invalid_argument&){
        exceptionThrown = true;
    }

    assert(exceptionThrown);
    assert(cpu.getPC() == 0);
    
    for(std::int32_t i = 0; i<32 ;i++){
        assert(cpu.readRegister(i) == 0);
    }

    std:: cout<< "Unsupported Instruction Protection test passed\n";
}

int main(){
    testArithmeticProgram();
    testNegativeImmediate();
    testZeroRegisterProtection();
    testRegisterDependency();
    testSubstraction();
    testUnsupportedInstructionProtection();

    return 0;
}