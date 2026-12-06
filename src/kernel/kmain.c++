/*

    Yo reader
    sooo myPtr is really a struct
    128_bit_UUID bootUUID, EFI_System_Table *efiSystemTable,
    const char *bootCommandLine, void *bootAddress
    u32 bootFlags, u8 bootDrive

    btw the ptrs are 64 bit

*/

#include <bios/boot.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

extern "C" void kmain(ZeroPage32 *bootData)
{
    *(char *)0xB8000 = 'Q';
    return;
}
