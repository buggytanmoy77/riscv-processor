#include <iostream>
#include <cassert>
#include <cstdint>
#include "cpu.hpp"

void testCPUInitialization()
{
    CPU cpu;

    assert(cpu.getPC() == 0);

    for (std::uint32_t i = 0; i < 32; ++i)
    {
        assert(cpu.readRegister(i) == 0);
    }

    std::cout << "CPU initialization test passed\n";
}

void testPCAdvance()
{
    CPU cpu;

    cpu.advancePC();
    assert(cpu.getPC() == 4);

    cpu.advancePC();
    assert(cpu.getPC() == 8);

    cpu.advancePC();
    assert(cpu.getPC() == 12);

    std::cout << "PC advancement test passed\n";
}

void testSetPC()
{
    CPU cpu;

    cpu.setPC(100);

    cpu.advancePC();

    assert(cpu.getPC() == 104);

    std::cout <<"Set PC test passed\n";
}

void testCPURegisterAccess()
{
    CPU cpu;

    cpu.writeRegister(5,50);

    assert(cpu.readRegister(5) == 50);

    std::cout <<"CPU Register Access test passed\n";
}

void testCPUZeroRegister()
{
    CPU cpu;

    cpu.writeRegister(0,100);

    assert(cpu.readRegister(0) == 0);

    std::cout <<"CPU Zero Register test passed\n";
}	

void testCPUReset()
{
    CPU cpu;

    cpu.setPC(100);
    
    for(std::uint32_t i = 1; i<32; i++){
        cpu.writeRegister(i,i+1);
        assert(cpu.readRegister(i)==i+1);
    }
    cpu.reset();

    assert(cpu.getPC() == 0);
    for(std:: uint32_t i = 0; i<32; i++){
        assert(cpu.readRegister(i) == 0);
    }
    
    std:: cout<<"CPU Reset test passed\n";
}	

void testPCOverflow()
{
    CPU cpu;

    cpu.setPC(0xFFFFFFFCu);

    cpu.advancePC();

    assert(cpu.getPC() == 0);

    std::cout<< "PC Overflow test passed\n";
}

int main(){
    testCPUInitialization();
    testPCAdvance();
    testSetPC();
    testCPURegisterAccess();
    testCPUZeroRegister();
    testCPUReset();
    testPCOverflow();

    return 0;
}