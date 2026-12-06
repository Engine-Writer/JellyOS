#include <EFI.h++>
#include <System.h++>

extern "C" int kmain(EFITable* args)
{
    return Initialize(args);
}
