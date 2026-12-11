#include <bios/boot.h++>
#include <core/system.h++>
#include <drivers/api.hpp>
#include <drivers/terminal.h++>
#include <kstl/runtime.hpp>
#include <kstl/utility.hpp>
#include <utilities/types.h++>

static bool driver_entry()
{
    Terminal::puts("Hey there!");
    return true;
}

REGISTER_DRIVER(my_driver, "My sick driver", "Does cool things", "1.0.0", DRVLICENSE_DEFAULT,
                Jelly::Drivers::DriverInitOrder::Urgent, driver_entry, nullptr);

int Jelly::Kernel::System::initialize([[maybe_unused]] ZeroPage32 *args)
{
    auto kstd_init = kstd::init({.allocator_info = {// TODO: Memory allocator
                                                    .alloc = [](size_t) -> void * { return nullptr; },
                                                    .free = [](void *) -> void {}},
                                 // TODO: Panic Function
                                 .panic = []() {}});
    if (!kstd_init)
    {
        __builtin_trap(); // Fuck you bitch
        // TODO: Panic!
    }

    Terminal::initialize();
    Terminal::clear(Terminal::make_color(Terminal::VGAColor::MAGENTA, Terminal::VGAColor::BLUE));
    Terminal::puts("Hello, World!\n");

    if (!kstd_init)
        Terminal::puts("KSTD failed btw\n");
    else
        Terminal::puts("KSTD succeeded yaey\n");
    Jelly::Drivers::initialize_some(Jelly::Drivers::DriverInitOrder::Urgent);

    return 0;
}
