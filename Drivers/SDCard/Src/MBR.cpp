#include "MBR.hpp"

#include "string.h"

namespace SD{
    PartitionEntry::PartitionEntry(const uint8_t* address){
        memcpy(rawData,address,BYTE_SIZE);
    }

    PartitionEntry::PartitionTypeID PartitionEntry::getPartitionType(){
        return member.PartitionType;
    }
    uint32_t PartitionEntry::getStartSectorIndex(){
        return member.StartSectorIndex;
    }

    uint32_t PartitionEntry::getSectorSize(){
        return member.SectorSize;
    }
    uint32_t PartitionEntry::getPartitionStorage(){
        return member.SectorSize * SECTOR_BYTE_SIZE;
    }

    bool PartitionEntry::isValid(){
        return (member.status != 0x00 ? true : false);
    }
}