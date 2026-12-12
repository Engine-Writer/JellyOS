#pragma once

#include <utilities/types.h++>

#ifdef __cplusplus
constexpr u16 UNUSED_PORT_X86 = 0x80;
#else
#define UNUSED_PORT_X86 0x80
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    void __attribute__((cdecl)) outb_x86(u16 port, u8 value);
    u8 __attribute__((cdecl)) inb_x86(u16 port);

    void __attribute__((cdecl)) outw_x86(u16 port, u16 value);
    u16 __attribute__((cdecl)) inw_x86(u16 port);

    void __attribute__((cdecl)) outl_x86(u16 port, u32 value);
    u32 __attribute__((cdecl)) inl_x86(u16 port);

#ifdef __cplusplus
}
#endif
