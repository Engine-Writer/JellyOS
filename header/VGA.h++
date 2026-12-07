#ifndef VGA_JELLY_HPP
#define VGA_JELLY_HPP

using VGA = unsigned char;

constexpr auto FRAMEBUFFER_LOCATION{ 0xB8000 };

void* operator new(unsigned)
{
    return reinterpret_cast<VGA*>(FRAMEBUFFER_LOCATION); // temp memory, so don't ask.
}

#endif
