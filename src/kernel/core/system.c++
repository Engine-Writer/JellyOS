/*

    Yo reader
    sooo myPtr is really a struct
    128_bit_UUID bootUUID, EFI_System_Table *efiSystemTable,
    const char *bootCommandLine, void *bootAddress
    u32 bootFlags, u8 bootDrive

    btw the ptrs are 64 bit

*/

#include <bios/boot.h++>
#include <core/system.h++>
#include <drivers/terminal.h++>
#include <utilities/types.h++>

int Jelly::Kernel::System::Initialize([[maybe_unused]] ZeroPage32 *args)
{
    Terminal::initialize();
    Terminal::clear(Terminal::make_color(Terminal::VGAColor::MAGENTA, Terminal::VGAColor::BLUE));
    Terminal::writestring("Hello, World!\n");
    Terminal::set_cursor_position({.x = 14, .y = 0});
    return 0;
}
