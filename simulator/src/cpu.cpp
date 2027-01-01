#include "cpu.hpp"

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