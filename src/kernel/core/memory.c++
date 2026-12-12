#include <arch/native/memory.h++>
#include <boot/boot.h++>
#include <kstl/utility.hpp>
#include <utilities/helpers.h++>
#include <utilities/linker.h++>

#include <arch/native/memory.h++>
#include <core/memory.h++>

/// TODO: MOVE TO PAGING.H++
void *operator new(size_t, void *pt) noexcept
{
    return pt;
}

void *operator new[](size_t, void *pt) noexcept
{
    return pt;
}

void operator delete(void *, void *) noexcept;
void operator delete[](void *, void *) noexcept;

using namespace Jelly::Memory;
using namespace Jelly::Boot;

BuddyAllocator alloc_map{};

using Jelly::Arch::Native::Memory::PAGE_SIZE;

void Jelly::Memory::initialize([[maybe_unused]] Jelly::Boot::ZeroPage *args)
{
    for (size_t idx = 0; idx < mmap_ent.n_entries; ++idx)
    {
        const volatile BIOS::MemoryMap::Entry &mmap_i = mmap_ent.entries[idx];
        uintptr_t ibase = Helpers::alignup(static_cast<uintptr_t>(mmap_i.base), PAGE_SIZE);
        uintptr_t isize = (mmap_i.size - (ibase - static_cast<uintptr_t>(mmap_i.base))) & ~(PAGE_SIZE - 1);
        uintptr_t qbase = reinterpret_cast<uintptr_t>(Q_image_memory_end);

        if (mmap_i.mem_type != BIOS::MemoryMap::MemoryType::Available)
        {
            continue;
        }
        if (ibase < qbase)
            continue;

        if (isize < PAGE_SIZE)
        {
            continue;
        }
    }
}
