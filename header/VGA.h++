#ifndef VGA_JELLY_HPP
#define VGA_JELLY_HPP

using VGA = unsigned char;

void* operator new(unsigned)
{
    return reinterpret_cast<char*>(0xB8000); // temp memory, so don't ask.
}

#endif
