#pragma once

#include <utilities/types.h++>

struct [[gnu::packed]] CPUIDReturnX86
{
    u32 eax;
    u32 ebx;
    u32 ecx;
    u32 edx;
};

#ifdef __cplusplus
extern "C"
{
#endif

    void __attribute__((cdecl)) set_property_x86(u32 port, u64 value);
    u64 __attribute__((cdecl)) get_property_x86(u32 port);

    void __attribute__((cdecl)) cpuid_x86(u32 leaf, u32 subleaf, CPUIDReturnX86 *out); // WARNING: TRICK EXPLOSION
    u64 __attribute__((cdecl)) cpuid_leaf1_x86();
    void init_x86();

#ifdef __cplusplus
}
#endif
