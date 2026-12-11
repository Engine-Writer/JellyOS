#pragma once

#include <arch/x86/hal/hal.h++>

namespace Jelly::Arch::Native::HAL
{
#ifdef __i386__
using namespace Jelly::Arch::x86::HAL;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Arch::Native::HAL
