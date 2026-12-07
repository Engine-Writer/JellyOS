#ifndef EFI_JELLY_HPP
#define EFI_JELLY_HPP

struct [[gnu::packed]] EFITable
{
    
};

struct [[gnu::packed]] MBRData
{
    unsigned char bootstrap_code_area1[218];
    unsigned short disk_timestamp;
    unsigned char original_physical_drive;
    unsigned char seconds;
    unsigned char minutes;
    unsigned char hours;
    unsigned char bootstrap_code_area2[216];
    unsigned disk_signature;
    unsigned protected_disk_signature;
    unsigned long long partition_entry1[2];
    unsigned long long partition_entry2[2];
    unsigned long long partition_entry3[2];
    unsigned long long partition_entry4[2];
    unsigned char boot_signature1;
    unsigned char boot_signature2;
};

#endif
