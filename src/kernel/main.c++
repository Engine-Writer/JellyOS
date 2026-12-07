#include <EFI.h++>
#include <System.h++>

extern "C" int kmain([[maybe_unused]] EFITable* args)
{
    using namespace Jelly::Kernel::System;
    return Initialize(args);
}
