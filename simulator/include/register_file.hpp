#pragma once

#include <array>
#include <cstdint>

class RegisterFile
{
private:
    std::array<std::uint32_t, 32> registers_ {};

public:
    std::uint32_t read(std::uint32_t index) const;

    void write(std::uint32_t index, std::uint32_t value);

    void reset();
};