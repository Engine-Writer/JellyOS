#include <arch/x86/hal.h++>
#include <core/hal.h++>

extern "C" uint8_t mmap_ent[];
//        ecx:edx
extern "C" uint64_t x86_cpuid_leaf1();

namespace Jelly::Arch::x86 {
    MemoryMap* get_memory_map() {
        return reinterpret_cast<MemoryMap*>(mmap_ent);
    }

    HAL::ProcessorInfo get_processor_info() {
        uint64_t ret = x86_cpuid_leaf1();
        uint32_t edx = ret & 0xFFFF'FFFF;
        uint32_t ecx = ret >> 32;

        HAL::ProcessorInfo pinfo;
        pinfo.capabilities.cap[0] = ecx;
        pinfo.capabilities.cap[1] = edx;

        return pinfo;
    }
}

namespace Jelly::HAL {
    InitData initalize(InitArgs args) {
        InitData ret;

        x86_init(args);
        ProcessorInfo pinfo = Arch::x86::get_processor_info();
        Arch::x86::MemoryMap *mmap = Arch::x86::get_memory_map();

        ret.processor_info = pinfo;
        for (size_t i = 0; i < mmap->n_entries; ++i) {
            Arch::x86::MemoryMap::Entry entry = mmap->entries[i];
            uint8_t usage;
            if (entry.mem_type == Arch::x86::MemoryMap::MemoryType::Available) {
                usage = 0;
            } else {
                usage = static_cast<uint8_t>(entry.mem_type) + 1;
            }
            ret.memory_map.entries.push_back({
                .start = static_cast<uintptr_t>(entry.base),
                .end = static_cast<uintptr_t>(entry.base + entry.size - 1),
                .usage = usage
            });
        }

        return ret;
    }

    void raise_int(InterruptID int_) {
        switch (int_) {
            case InterruptID::syscall:
                Arch::x86::asm_int(0x80);
                break;
            case InterruptID::illegal_instruction:
                Arch::x86::asm_int(0x6);
                break;
        }
    }
}
