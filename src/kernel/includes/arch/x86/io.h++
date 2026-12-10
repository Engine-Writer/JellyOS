#pragma once

#include <utilities/types.h++>

#ifdef __cplusplus
constexpr uint16_t UNUSED_PORT = 0x80;
#else
#define UNUSED_PORT 0x80
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    void __attribute__((cdecl)) outb(uint16_t port, uint8_t value);
    uint8_t __attribute__((cdecl)) inb(uint16_t port);

    void __attribute__((cdecl)) outw(uint16_t port, uint16_t value);
    uint16_t __attribute__((cdecl)) inw(uint16_t port);

    void __attribute__((cdecl)) outl(uint16_t port, uint32_t value);
    uint32_t __attribute__((cdecl)) inl(uint16_t port);

    void __attribute__((cdecl)) fastA20Reboot();

#ifdef __cplusplus
}
#endif

static inline void iowait()
{
    outb(UNUSED_PORT, 0);
}

static inline void cpuGetMSR(uint32_t msr, uint32_t &eax, uint32_t &edx)
{
    // Inline assembly to read from the MSR
    asm("rdmsr"                // MSR read instruction
        : "=a"(eax), "=d"(edx) // Output: EAX and EDX will store the 64-bit MSR value
        : "c"(msr)             // Input: MSR to read from
    );
}

static inline void cpuSetMSR(uint32_t msr, uint32_t eax, uint32_t edx)
{
    // Inline assembly to write to the MSR
    asm("wrmsr"                        // MSR write instruction
        :                              // No outputs
        : "c"(msr), "a"(eax), "d"(edx) // MSR, EAX (lower 32 bits), EDX (upper 32 bits)
    );
}

static inline uint8_t apicEnablable()
{
    uint32_t edx;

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
    uint32_t eax, edx_base;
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
