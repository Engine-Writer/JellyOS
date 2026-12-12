#pragma once

#include <arch/x86/io/io.h++>

namespace Jelly::Arch::Native::IO
{
#ifdef __i386__
using namespace Jelly::Arch::x86::IO;
#else
#error "Unsupported architecture"  // TODO: ADD MORE ARCHS
#endif
} // namespace Jelly::Arch::Native::IO
