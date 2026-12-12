#pragma once

#include <arch/x86/cpu/cpu.h++>

namespace Jelly::Arch::Native::CPU
{
#ifdef __i386__
using namespace Jelly::Arch::x86::CPU;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Arch::Native::CPU
