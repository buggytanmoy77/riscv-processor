#pragma once

#include <cstdint>
#include "register_file.hpp"

class CPU
{
private:
    RegisterFile registers_ {};
    std::uint32_t pc_ {};

public:
    std::uint32_t getPC() const;

    void setPC(std::uint32_t address);

    void advancePC();

    std::uint32_t readRegister(std::uint32_t index) const;

    void writeRegister(std::uint32_t index,
                       std::uint32_t value);

    void reset();

    void execute(std::uint32_t instruction);
};