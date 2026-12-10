#include <drivers/api.hpp>

namespace drivers
{
extern "C"
{
    extern driver __drivers_start[];
    extern driver __drivers_end[];
}

void initialize_some(driver_init_order order)
{
    for (driver *current = __drivers_start; current < __drivers_end; ++current)
    {
        if (current && !current->initialized && current->order == order && current->init)
        {
            current->init();
            current->initialized = true;
        }
    }
}
} // namespace drivers
