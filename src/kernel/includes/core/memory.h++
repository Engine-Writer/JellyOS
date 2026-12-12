#pragma once

#include <arch/native/memory.h++>
#include <boot/boot.h++>
#include <utilities/types.h++>

namespace Jelly::Memory
{
constexpr size_t INVALID_IDX = SIZE_MAX;
constexpr size_t MAX_ORDER = 10;

struct BuddyAllocator
{
    enum class PageType : u8
    {
        Available,
        Used,
        Reserved,
        Interior,
        Selfish,
        SystemIO,
        Bad
    };
    struct PageInfo
    {
        size_t next_idx;
        size_t prev_idx;

        u8 order;
        PageType state;
    };

    struct BuddyRegion
    {
        Jelly::Arch::Native::Memory::phys_addr_t base;
        size_t page_count;

        PageInfo *pages;
        size_t free_lists[MAX_ORDER + 1];
    };

    BuddyRegion *regions;
    size_t n_regions;
};
void initialize([[maybe_unused]] Jelly::Boot::ZeroPage *args);
} // namespace Jelly::Memory
