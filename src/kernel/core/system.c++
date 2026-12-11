#include "kstl/string_view.hpp"
#include <bios/boot.h++>
#include <core/hal.h++>
#include <core/system.h++>
#include <drivers/api.hpp>
#include <drivers/terminal.h++>
#include <kstl/runtime.hpp>
#include <kstl/utility.hpp>
#include <utilities/types.h++>

// TODO: Remove this once memory allocator is finished
static uint8_t bump_alloc_buf[4096] = {};
static uint32_t bump_alloc_ptr = 0;

namespace Jelly::Kernel::System
{
int initialize([[maybe_unused]] ZeroPage32 *args)
{
    kstd::rt_init kstl_init_data;
    kstl_init_data.allocator_info.alloc = [](size_t sz) -> void * {
        uint8_t *mem = bump_alloc_buf + bump_alloc_ptr;
        bump_alloc_ptr += sz;
        if (bump_alloc_ptr > 4096)
        {
            panic("BSS reserved Heap Exhausted!");
        }
        return mem;
    }; 

    kstl_init_data.allocator_info.free = [](void *) -> void {};
    kstl_init_data.panic = [] { panic("kstl panic!"); }; // how does this work? please fix @noerolo or nullstack
                                                         //
    auto kstd_init = kstd::init(kstl_init_data);

    if (!kstd_init)
    {
        panic("initialization of kernel failed!");
    }

    // Initialize HAL
    // This also initializes the FPU on x86
    Jelly::HAL::InitData hal_init = Jelly::HAL::initialize({});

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


void panic(const char* reason = "no reason given")
{
    Terminal::clear(Terminal::make_color(Terminal::VGAColor::RED, Terminal::VGAColor::BLACK));
    Terminal::puts("\n~-![[KERNEL PANIC]]!-~\n");
    Terminal::puts("Panic message recieved: ");
    Terminal::puts(reason);
    Terminal::puts("\n\n\n Restart your PC.");
L0:
    asm volatile("cli");
    asm volatile("hlt");
    goto L0;
}

} // namespace Jelly::Kernel::System
