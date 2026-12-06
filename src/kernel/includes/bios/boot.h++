#pragma once

#include <utilities/helpers.h++>
#include <utilities/types.h++>

struct PACKED ZeroPage32
{
    const char bootPartitionUUID[16];

    const char *UEFISystemTablePointerLow;
    u32 UEFISystemTablePointerHigh; // better pray that this shit be 0

    const char *bootCommandLineStringLow;
    u32 bootCommandLineStringHigh; // better pray that this shit be 0

    const u32 bootFlags; // did we boot off of UEFI and shi
    union PACKED ZeroPageData {
        struct PACKED BIOSData
        {
            u8 drive;
        } biosData;
    };
};

struct PACKED ZeroPage64
{
    const char bootPartitionUUID[16];

    const char *UEFISystemTablePointer;
    const char *bootCommandLineString;

    const u32 bootFlags; // did we boot off of UEFI and shi
    union PACKED ZeroPageData {
        struct PACKED BIOSData
        {
            u8 drive;
        } biosData;
    };
};
