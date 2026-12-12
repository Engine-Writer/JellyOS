#pragma once

#include <arch/x86/memory/memory.h++>

namespace Jelly::Arch::Native::Memory
{
#ifdef __i386__
using namespace Jelly::Arch::x86::Memory;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Arch::Native::Memory
