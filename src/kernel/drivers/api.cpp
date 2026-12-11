#include <drivers/api.hpp>

namespace Jelly::Drivers
{
extern "C"
{
    extern Driver __drivers_start[];
    extern Driver __drivers_end[];
}

void initialize_some(DriverInitOrder order)
{
    for (Driver *current = __drivers_start; current < __drivers_end; ++current)
    {
        if (current && !current->initialized && current->order == order && current->init)
        {
            current->init();
            current->initialized = true;
        }
    }
}
} // namespace Jelly::Drivers
