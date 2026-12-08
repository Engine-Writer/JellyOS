#pragma once

#include <utilities/types.h++>

#ifdef __cplusplus
constexpr u16 UNUSED_PORT = 0x80;
#else
#define UNUSED_PORT 0x80
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    void __attribute__((cdecl)) outb(u16 port, u8 value);
    u8 __attribute__((cdecl)) inb(u16 port);

    void __attribute__((cdecl)) outw(u16 port, u16 value);
    u16 __attribute__((cdecl)) inw(u16 port);

    void __attribute__((cdecl)) outl(u16 port, u32 value);
    u32 __attribute__((cdecl)) inl(u16 port);

    void __attribute__((cdecl)) fastA20Reboot();

#ifdef __cplusplus
}
#endif

static inline void iowait()
{
    outb(UNUSED_PORT, 0);
}

static inline void cpuGetMSR(u32 msr, u32 &eax, u32 &edx)
{
    // Inline assembly to read from the MSR
    asm("rdmsr"                // MSR read instruction
        : "=a"(eax), "=d"(edx) // Output: EAX and EDX will store the 64-bit MSR value
        : "c"(msr)             // Input: MSR to read from
    );
}

static inline void cpuSetMSR(u32 msr, u32 eax, u32 edx)
{
    // Inline assembly to write to the MSR
    asm("wrmsr"                        // MSR write instruction
        :                              // No outputs
        : "c"(msr), "a"(eax), "d"(edx) // MSR, EAX (lower 32 bits), EDX (upper 32 bits)
    );
}

static inline u8 apicEnablable()
{
    u32 edx;

    // CPUID with EAX = 1 to get feature information
    __asm__ volatile("cpuid"
                     : "=d"(edx)    // Store EDX result (APIC bit is bit 9)
                     : "a"(1)       // Set EAX = 1 (Feature Information)
                     : "ecx", "ebx" // Clobbered registers
    );

    // Check if APIC is supported by the CPU (bit 9)
    if ((edx & (1 << 9)) == 0)
    {
        return 0; // APIC is not supported by the CPU
    }

    // Get the APIC base address from MSR 0x1B
    u32 eax, edx_base;
    cpuGetMSR(0x1B, eax, edx_base); // APIC Base MSR

    // Check if the APIC is currently enabled (bit 11)
    if (edx_base & (1 << 11))
    {
        return 1; // APIC is enabled
    }

    // Check if APIC can be enabled by writing to the MSR (if bit 11 is not set)
    if ((edx_base & (1 << 10)) != 0)
    {
        // If bit 10 is set, it means the system can enable the APIC by writing to MSR
        return 2; // APIC is not enabled, but it can be enabled
    }

    return 3; // APIC is not enabled, and cannot be enabled
}
