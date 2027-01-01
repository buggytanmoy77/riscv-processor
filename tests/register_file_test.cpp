#include <iostream>
#include <cassert>
#include <stdexcept>

#include "register_file.hpp"

void testInitialization()
{
    RegisterFile registers;

    for (std::uint32_t i = 0; i < 32; ++i)
    {
        assert(registers.read(i) == 0);
    }

    std::cout << "Initialization test passed\n";
}

void testReadWrite()
{
    RegisterFile registers;

    registers.write(5, 100);

    assert(registers.read(5) == 100);

    std::cout << "Read-write test passed\n";
}

void testInvalidRead()
{
    RegisterFile registers;

    bool exceptionThrown {false};

    try
    {
        registers.read(32);
    }
    catch (const std::out_of_range&)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "Invalid read test passed\n";
}

void testZeroRegister()
{
    RegisterFile registers;
    registers.write(0,100);
    assert(registers.read(0) == 0);

    std::cout<<"Zero Register test passed\n";
}

void testRegisterIndependence()
{
    RegisterFile registers;
    
    registers.write(5,10);
    registers.write(6,20);

    assert(registers.read(5) == 10);
    assert(registers.read(6) == 20);

    std::cout<<"Register Independence test passed\n";
}

void testOverwrite()
{
    RegisterFile registers;

    registers.write(5,10);
    registers.write(5,50);

    assert(registers.read(5) == 50);

    std::cout<<"Overwrite test passed\n";
}

void testMaximumIndex()
{
    RegisterFile registers;

    registers.write(31,0xFFFFFFFFu);

    assert(registers.read(31) == 0xFFFFFFFFu);

    std::cout<<"Maximum Index test passed\n";
}

void testReset()
{
    RegisterFile registers;

    for(std:: uint32_t i = 1; i < 32; i++){
        registers.write(i,i+1);
        assert(registers.read(i)==i+1);
    }

    registers.reset();

    for(std:: uint32_t i = 0; i < 32; i++){
        assert(registers.read(i) == 0);
    }

    std:: cout<<"Reset test passed\n";
}

void testInvalidWrite()
{
    RegisterFile registers;

    bool exceptionThrown {false};

    try
    {
        registers.write(32,10);
    }
    catch (const std::out_of_range&)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "Invalid write test passed\n";
}

int main(){
    testInitialization();
    testReadWrite();
    testInvalidRead();
    testInvalidWrite();
    testZeroRegister();
    testRegisterIndependence();
    testOverwrite();
    testMaximumIndex();
    testReset();

    return 0;
}