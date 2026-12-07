#ifndef SYSTEM_JELLY_HPP
#define SYSTEM_JELLY_HPP

#include "EFI.h++"
#include "VGA.h++"

namespace Jelly::Kernel::System
{
    int Initialize([[maybe_unused]] EFITable* args)
    {
        VGA* buffer{ new VGA };
        *buffer = 'Q';
        return 0;
    }
}

#endif
