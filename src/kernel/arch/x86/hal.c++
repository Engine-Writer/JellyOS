#include <arch/x86/hal.h++>
#include <core/hal.h++>

extern "C" u8 mmap_ent[];

extern "C" Arch::x86::MemoryMap* x86_get_memory_map() {
    return reinterpret_cast<Arch::x86::MemoryMap*>(mmap_ent);
}

namespace Jelly::Kernel::HAL {
    InitData initalize(InitArgs args) {
        InitData ret;

        x86_init(args);
        ProcessorInfo pinfo = x86_get_processor_info();
        Arch::x86::MemoryMap *mmap = x86_get_memory_map();

        ret.processor_info = pinfo;
        for (size_t i = 0; i < mmap->n_entries; ++i) {
            Arch::x86::MemoryMap::Entry entry = mmap->entries[i];
            u8 usage;
            if (entry.mem_type == Arch::x86::MemoryMap::MemoryType::Available) {
                usage = 0;
            } else {
                usage = static_cast<u8>(entry.mem_type) + 1;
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
