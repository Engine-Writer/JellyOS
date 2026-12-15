#include "kstl/string_view.hpp"
#include <boot/boot.h++>
#include <core/hal.h++>
#include <core/system.h++>
#include <drivers/api.h++>
#include <drivers/terminal.h++>
#include <kstl/runtime.hpp>
#include <kstl/utility.hpp>
#include <utilities/types.h++>

// TODO: Remove this once memory allocator is finished
static u8 bump_alloc_buf[4096] = {};
static size_t bump_alloc_ptr = 0;

namespace Jelly::Kernel::System
{
int initialize([[maybe_unused]] Jelly::Boot::ZeroPage *args)
{
    Jelly::Drivers::initialize_some(Drivers::DriverInitOrder::Urgent);

    // TODO: Initialize proper memory allocator, and also change kSTL's allocator to that asw
    // Jelly::Drivers::initialize_some(Drivers::DriverInitOrder::AfterMem);
    kstd::rt_init kstl_init_data;
    kstl_init_data.allocator_info.alloc = [](size_t sz) -> void * {
        u8 *mem = bump_alloc_buf + bump_alloc_ptr;
        bump_alloc_ptr += sz;
        if (bump_alloc_ptr > 4096)
        {
            panic("BSS reserved Heap Exhausted!");
        }
        return mem;
    };

    kstl_init_data.allocator_info.free = [](void *) -> void {};
    kstl_init_data.panic = [] { panic("kstl panic!"); }; // how does this work? please fix @noerolo or nullstack
    auto kstd_init = kstd::init(kstl_init_data);

    if (!kstd_init)
    {
        panic("initialization of kernel failed!");
    }

    // Initialize HAL
    // This also initializes the FPU on x86
    HAL::InitData hal_init = HAL::initialize({});

    Drivers::initialize_some(Drivers::DriverInitOrder::Normal);

    Drivers::Terminal::clear(
        Drivers::Terminal::make_color(Drivers::Terminal::VGAColor::MAGENTA, Drivers::Terminal::VGAColor::BLUE));
    Drivers::Terminal::puts("Hello, World!\n");

    if (!kstd_init)
        panic("KSTL Failed to initialise"); // btw i have a new terminal font. 
    else
        Drivers::Terminal::puts("KSTD succeeded yaey\n");

    return 0;
}


void panic(const char *reason = "no reason given")
{
    Drivers::Terminal::clear(
        Drivers::Terminal::make_color(Drivers::Terminal::VGAColor::RED, Drivers::Terminal::VGAColor::BLACK));
    Drivers::Terminal::puts("\n~-![[KERNEL PANIC]]!-~\n");
    Drivers::Terminal::puts("Panic message recieved: ");
    Drivers::Terminal::puts(reason);
    Drivers::Terminal::puts("\n\n\n Restart your PC.");
    /*
L0:
    asm volatile("cli");
    asm volatile("hlt");
    goto L0;
    */ // comment in case 
    for(;;); // guys?  
}

} // namespace Jelly::Kernel::System
