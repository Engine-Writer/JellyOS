#pragma once

#include <arch/x86/interrupts/interrupts.h++>

namespace Jelly::Arch::Native::Interrupts
{
#ifdef __i386__
using namespace Jelly::Arch::x86::Interrupts;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Arch::Native::Interrupts
