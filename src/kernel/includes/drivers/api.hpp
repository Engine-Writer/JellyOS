#pragma once

#include <kstl/string_view.hpp>

namespace drivers
{

enum class driver_init_order
{
    urgent = 0,
    after_mem = 1,
    normal = 2,
};

// so kstd::string_view cannot be made
// so we have to use defines for this
#define DRVLICENSE_GPL "GPL"
#define DRVLICENSE_GPL2 "GPL2"
#define DRVLICENSE_GPL3 "GPL3"

#define DRVLICENSE_BSD0 "BSD0"
#define DRVLICENSE_BSD2 "BSD2"
#define DRVLICENSE_BSD3 "BSD3"
#define DRVLICENSE_BSD4 "BSD4"

#define DRVLICENSE_APACHE "Apache"

#define DRVLICENSE_MIT "MIT"

#define DRVLICENSE_MPL "MPL"

#define DRVLICENSE_CC0 "CC0"

#define DRVLICENSE_PROPRIETARY "Proprietary"

#define DRVLICENSE_DEFAULT DRVLICENSE_GPL3

struct driver
{
    using init_fn_t = bool (*)(void);
    using exit_fn_t = void (*)(void);

    const char *name = "???", *description = "???", *version = "1.0.0", *license = DRVLICENSE_DEFAULT;

    init_fn_t init = nullptr;
    exit_fn_t exit = nullptr;

    driver_init_order order = driver_init_order::normal;
    bool initialized = false;
};

void initialize_some(driver_init_order order);
} // namespace drivers

#define REGISTER_DRIVER(symbol, driver_name, driver_description, driver_version, driver_license, driver_order,         \
                        init_function, exit_function)                                                                  \
    [[gnu::section(".drivers"), gnu::used, gnu::aligned(8)]] static drivers::driver symbol = {                         \
        .name = driver_name,                                                                                           \
        .description = driver_description,                                                                             \
        .version = driver_version,                                                                                     \
        .license = driver_license,                                                                                     \
        .init = init_function,                                                                                         \
        .exit = exit_function,                                                                                         \
        .order = driver_order,                                                                                         \
        .initialized = false}
