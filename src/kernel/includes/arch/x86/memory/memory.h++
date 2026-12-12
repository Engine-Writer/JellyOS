#pragma once

#include <arch/x86/memory/paging.h++>
#include <boot/boot.h++>
#include <utilities/types.h++>

namespace Jelly::Arch::x86::Memory
{
using phys_addr_t = uintptr_t;
using virt_addr_t = uintptr_t;
constexpr size_t PAGE_SIZE = 4096;
} // namespace Jelly::Arch::x86::Memory
