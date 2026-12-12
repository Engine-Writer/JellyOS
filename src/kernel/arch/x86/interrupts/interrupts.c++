#include <arch/x86/interrupts/interrupts.h++>
#include <core/interrupts.h++>

namespace Jelly::Arch::x86::Interrupts
{
void raise_int(Jelly::Interrupts::InterruptID int_)
{
    switch (int_)
    {
    case Jelly::Interrupts::InterruptID::syscall:
        asm_int(0x80);
        break;
    case Jelly::Interrupts::InterruptID::illegal_instruction:
        asm_int(0x6);
        break;
    }
}

} // namespace Jelly::Arch::x86::Interrupts
