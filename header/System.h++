#ifndef SYSTEM_JELLY_HPP
#define SYSTEM_JELLY_HPP

#include "EFI.h++"

namespace Jelly::Kernel::System
{
    int Initialize(EFITable* args)
    {
        *reinterpret_cast<char*>(0xB8000);
    }
}

#endif
