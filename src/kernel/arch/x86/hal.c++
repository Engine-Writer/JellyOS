#include <arch/x86/hal.h++>
#include <core/hal.h++>
#include <utilities/types.h++>

extern "C" u8 mmap_ent[];
//        ecx:edx
extern "C" u64 x86_cpuid_leaf1();

namespace Jelly::Arch::x86
{
MemoryMap *get_memory_map()
{
    return reinterpret_cast<MemoryMap *>(mmap_ent);
}

HAL::ProcessorInfo get_processor_info()
{
    u64 ret = x86_cpuid_leaf1();
    u32 ecx = ret & 0xFFFF'FFFF;
    u32 edx = ret >> 32;

    HAL::ProcessorInfo pinfo;
    pinfo.capabilities.cap[0] = ecx;
    pinfo.capabilities.cap[1] = edx;

    return pinfo;
}
} // namespace Jelly::Arch::x86

namespace Jelly::HAL
{
InitData initialize(InitArgs args)
{
    InitData ret;

    x86_init(args);
    ProcessorInfo pinfo = Arch::x86::get_processor_info();
    Arch::x86::MemoryMap *mmap = Arch::x86::get_memory_map();

    ret.processor_info = pinfo;
    for (size_t i = 0; i < mmap->n_entries; ++i)
    {
        Arch::x86::MemoryMap::Entry entry = mmap->entries[i];
        u8 usage;
        if (entry.mem_type == Arch::x86::MemoryMap::MemoryType::Available)
        {
            usage = 0;
        }
        else
        {
            usage = static_cast<uint8_t>(entry.mem_type) + 1;
        }
        ret.memory_map.entries.push_back({.start = static_cast<uintptr_t>(entry.base),
                                          .end = static_cast<uintptr_t>(entry.base + entry.size - 1),
                                          .usage = usage});
    }

    return ret;
}

void raise_int(InterruptID int_)
{
    switch (int_)
    {
    case InterruptID::syscall:
        Arch::x86::asm_int(0x80);
        break;
    case InterruptID::illegal_instruction:
        Arch::x86::asm_int(0x6);
        break;
    }
}
} // namespace Jelly::HAL
