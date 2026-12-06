#ifndef SYSTEM_JELLY_HPP
#define SYSTEM_JELLY_HPP

#include "EFI.h++"

inline namespace Jelly::Kernel::System
{
    int Initialize(EFITable* args)
    {
        *static_cast<char*>(0xB8000);
    }
}

#endif
