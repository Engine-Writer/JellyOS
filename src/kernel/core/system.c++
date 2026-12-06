#include <bios/boot.h++>
#include <core/system.h++>
#include <drivers/terminal.h++>
#include <kstl/runtime.hpp>
#include <utilities/types.h++>

int Jelly::Kernel::System::Initialize([[maybe_unused]] ZeroPage32 *args)
{
    auto kstd_init = kstd::init({.allocator_info = {// TODO: Memory allocator
                                                    .alloc = [](size_t) -> void * { return nullptr; },
                                                    .free = [](void *) -> void {}},
                                 // TODO: Panic Function
                                 .panic = []() {}});
    if (!kstd_init)
    {
        // TODO: Panic!
    }

    Terminal::initialize();
    Terminal::clear(Terminal::make_color(Terminal::VGAColor::MAGENTA, Terminal::VGAColor::BLUE));
    Terminal::writestring("Hello, World!\n");
    Terminal::set_cursor_position({.x = 0, .y = 2});
    if (!kstd_init)
        Terminal::writestring("KSTD failed btw\n");
    else
        Terminal::writestring("KSTD succeeded yaey\n");

    return 0;
}
