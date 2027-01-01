#include "register_file.hpp"

using namespace std;

std::uint32_t RegisterFile::read(std::uint32_t index) const
{
    if(index == 0)return 0;
    return registers_.at(index);
}

void RegisterFile::write(std::uint32_t index, std::uint32_t value)
{
    if(index == 0)return;
    registers_.at(index) = value;
}

void RegisterFile::reset()
{
    registers_.fill(0);
}