#include "arch/x86/cpu/cpu_asm.h++"
#include "kstl/string.hpp"
#include <arch/x86/cpu/cpu.h++>
#include <arch/x86/hal/hal.h++>
#include <core/hal.h++>
#include <core/interrupts.h++>
#include <core/memory.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::CPU
{
ProcessorInfo get_processor_info()
{
    ProcessorInfo pinfo{};

    // CPUID leaf 0: vendor and maximum basic leaf
    auto vendor_id = cpuid(0, 0);

    kstd::memcpy(&pinfo.vendor[0], &vendor_id.ebx, 4);
    kstd::memcpy(&pinfo.vendor[4], &vendor_id.edx, 4);
    kstd::memcpy(&pinfo.vendor[8], &vendor_id.ecx, 4);
    pinfo.vendor[12] = '\0';

    pinfo.max_basic_leaf = vendor_id.eax;

    if (pinfo.max_basic_leaf >= 1)
    {
        auto cap = cpuid(1, 0);

        pinfo.signature = cap.eax;

        u8 base_family = (cap.eax >> 8) & 0xF;
        u8 base_model = (cap.eax >> 4) & 0xF;
        u8 ext_family = (cap.eax >> 20) & 0xFF;
        u8 ext_model = (cap.eax >> 16) & 0xF;

        pinfo.family = base_family;
        if (base_family == 0xF)
            pinfo.family += ext_family;

        pinfo.model = base_model;
        if (base_family == 0x6 || base_family == 0xF)
            pinfo.model |= ext_model << 4;

        pinfo.stepping = cap.eax & 0xF;
        pinfo.processor_type = (cap.eax >> 12) & 0x3;

        pinfo.legacy_brand_index = cap.ebx & 0xFF;
        pinfo.clflush_line_size = (cap.ebx >> 8) & 0xFF;
        pinfo.logical_processor_count = (cap.ebx >> 16) & 0xFF;
        pinfo.initial_apic_id = (cap.ebx >> 24) & 0xFF;

        pinfo.features_ecx = cap.ecx;
        pinfo.features_edx = cap.edx;
    }

    if (pinfo.max_basic_leaf >= 7)
    {
        auto leaf7 = cpuid(7, 0);

        pinfo.structured_features_ebx = leaf7.ebx;
        pinfo.structured_features_ecx = leaf7.ecx;
        pinfo.structured_features_edx = leaf7.edx;

        if (leaf7.eax >= 1)
        {
            auto leaf7_1 = cpuid(7, 1);

            pinfo.structured_features_7_1_eax = leaf7_1.eax;
            pinfo.structured_features_7_1_ebx = leaf7_1.ebx;
            pinfo.structured_features_7_1_ecx = leaf7_1.ecx;
            pinfo.structured_features_7_1_edx = leaf7_1.edx;
        }
    }

    if (pinfo.max_basic_leaf >= 0xD && (pinfo.features_ecx & (1u << 26)))
    {

        auto xsave = cpuid(0xD, 0);

        pinfo.xsave_supported_features = (static_cast<u64>(xsave.edx) << 32) | xsave.eax;

        pinfo.xsave_enabled_area_size = xsave.ebx;
        pinfo.xsave_max_area_size = xsave.ecx;

        auto xsave1 = cpuid(0xD, 1);

        pinfo.xsave_features_eax = xsave1.eax;
        pinfo.xsave_area_size = xsave1.ebx;
    }

    auto extended_max = cpuid(0x80000000, 0);
    pinfo.max_extended_leaf = extended_max.eax;

    if (pinfo.max_extended_leaf >= 0x80000001)
    {
        auto extended = cpuid(0x80000001, 0);

        pinfo.extended_features_ecx = extended.ecx;
        pinfo.extended_features_edx = extended.edx;
    }

    if (pinfo.max_extended_leaf >= 0x80000004)
    {
        u32 *brand = reinterpret_cast<u32 *>(pinfo.brand);

        for (u32 i = 0; i < 3; ++i)
        {
            auto result = cpuid(0x80000002 + i, 0);

            brand[i * 4 + 0] = result.eax;
            brand[i * 4 + 1] = result.ebx;
            brand[i * 4 + 2] = result.ecx;
            brand[i * 4 + 3] = result.edx;
        }

        pinfo.brand[48] = '\0';
    }

    if (pinfo.max_extended_leaf >= 0x80000007)
    {
        auto power = cpuid(0x80000007, 0);
        pinfo.power_features_edx = power.edx;
    }

    if (pinfo.max_extended_leaf >= 0x80000008)
    {
        auto address = cpuid(0x80000008, 0);

        // paging!!!
        pinfo.physical_address_bits = address.eax & 0xFF;
        pinfo.virtual_address_bits = (address.eax >> 8) & 0xFF;
    }

    return pinfo;
}
} // namespace Jelly::Arch::x86::CPU
