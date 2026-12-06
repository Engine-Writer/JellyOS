/*

    Yo reader
    sooo myPtr is really a struct
    128_bit_UUID bootUUID, EFI_System_Table *efiSystemTable,
    const char *bootCommandLine, void *bootAddress
    u32 bootFlags, u8 bootDrive

    btw the ptrs are 64 bit

*/

#include <boot.h++>
#include <utilities/types.h++>
#include <terminal.h++>

extern "C" void kmain(void *myPtr)
{
    *(char *)0xb8000 = 'Q';
    terminal_initialize();
    terminal_writestring("hey its me its verity ask me anything");
    return;
}
