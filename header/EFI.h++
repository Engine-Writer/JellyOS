#ifndef EFI_JELLY_HPP
#define EFI_JELLY_HPP


struct [[gnu::packed]] EFITable
{
    
};

struct [[gnu::packed]] MBRData
{
    uint8_t bootstrap_code_area1[218];
    uint16_t disk_timestamp;
    uint8_t original_physical_drive;
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t bootstrap_code_area2[216]
    uint32_t disk_signature;
    uint32_t protected_disk_signature;
    uint64_t partition_entry1[2];
    uint64_t partition_entry2[2];
    uint64_t partition_entry3[2];
    uint64_t partition_entry4[2];
    uint8_t boot_signature1;
    uint8_t boot_signature2;
};

#endif
