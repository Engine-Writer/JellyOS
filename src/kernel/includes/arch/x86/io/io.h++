#pragma once

#include "io_asm.h++"

namespace Jelly::Arch::x86::IO
{

static inline void outb(u16 port, u8 value)
{
    outb_x86(port, value);
}

static inline u8 inb(u16 port)
{
    return inb_x86(port);
}

static inline void outw(u16 port, u16 value)
{
    outw_x86(port, value);
}

static inline u16 inw(u16 port)
{
    return inw_x86(port);
}

static inline void outl(u16 port, u32 value)
{
    outl_x86(port, value);
}

static inline u32 inl(u16 port)
{
    return inl_x86(port);
}

static inline void iowait()
{
    outb(UNUSED_PORT_X86, 0);
}

} // namespace Jelly::Arch::x86::IO

// TODO: MOVE ELSEWHERE
// static inline u8 apic_enablable() {
//     u32 edx;
//
//     // CPUID with EAX = 1 to get feature information
//     __asm__ volatile(
//         "cpuid"
//         : "=d"(edx)    // Store EDX result (APIC bit is bit 9)
//         : "a"(1)       // Set EAX = 1 (Feature Information)
//         : "ecx", "ebx" // Clobbered registers
//     );
//
//     // Check if APIC is supported by the CPU (bit 9)
//     if ((edx & (1 << 9)) == 0) {
//         return 1; // APIC is not supported by the CPU
//     }
//
//     // Get the APIC base address from MSR 0x1B
//     u32 eax, edx_base;
//     cpu_get_MSR(0x1B, eax, edx_base); // APIC Base MSR
//
//     // Check if the APIC is currently enabled (bit 11)
//     if (edx_base & (1 << 11)) {
//         return 0; // APIC is enabled
//     }
//
//     // Check if APIC can be enabled by writing to the MSR (if bit 11 is not set)
//     if ((edx_base & (1 << 10)) != 0) {
//         // If bit 10 is set, it means the system can enable the APIC by writing to MSR
//         return 2; // APIC is not enabled, but it can be enabled
//     }
//
//     return 3; // APIC is not enabled, and cannot be enabled
// }
