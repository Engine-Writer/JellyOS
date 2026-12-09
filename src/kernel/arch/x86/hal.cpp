#include <arch/x86/hal.h++>

extern "C" u8 mmap_ent[];

extern "C" Arch::x86::MemoryMap* x86_get_memory_map() {
    return reinterpret_cast<Arch::x86::MemoryMap*>(mmap_ent);
}
