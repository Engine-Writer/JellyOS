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
#include <kstl/runtime.hpp>

extern "C" void kmain(void *myPtr)
{
    if (!kstd::init({
        .allocator_info = {
            // TODO: Memory allocator
            .alloc = [](size_t) -> void* {
                return nullptr;
            },
            .free = [](void *) -> void {}
        },
        // TODO: Panic Function
        .panic = []() {}
    })) {
        // TODO: Panic!
    }

    *(char *)0xB8000 = 'Q';
    return;
}
