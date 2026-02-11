#ifdef __cplusplus

#ifndef __STM32_MBR_H__
#define __STM32_MBR_H__

#include "string.h"

#include <stdint.h>

namespace SD {
    class PartitionEntry{
    public:
        static const uint32_t BYTE_SIZE  = 16;
        static const uint32_t PARTITION_COUNT_MAX = 4;
        static const uint32_t START_ADDRESS = 0x01BE;
        static const uint32_t SECTOR_BYTE_SIZE = 512;

        enum PartitionTypeID : uint8_t{
            FAT32_CHS   = 0x0B,
            FAT32_LBA   = 0x0C,
        };

    private:
        union {
            uint8_t rawData[BYTE_SIZE];

            struct {
                uint8_t         status;
                uint8_t         CHS_AddressFirst[3];
                PartitionTypeID PartitionType;
                uint8_t         CHS_AddressLast[3];
                uint32_t        StartSectorIndex;
                uint32_t        SectorSize;
            } member;
        };

    public:
        PartitionEntry(const uint8_t* address);

        PartitionTypeID getPartitionType();
        uint32_t        getStartSectorIndex();
        uint32_t        getSectorSize();
        uint32_t        getPartitionStorage();

        bool isValid();
    };
}

#endif // __STM32_MBR_H__

#endif // __cplusplus