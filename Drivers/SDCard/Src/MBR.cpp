#include "PartitionScheme/MBR.hpp"

#include "string.h"

namespace PartitionScheme{
    namespace MBR {
        PartitionEntry::PartitionEntry(const uint8_t* address){
            memcpy(rawData,address,BYTE_SIZE);
        }

        PartitionType PartitionEntry::getPartitionType(){
            return member.partitionType;
        }
        uint32_t PartitionEntry::getStartSectorIndex(){
            return member.startSectorIndex;
        }

        uint32_t PartitionEntry::getSectorSize(){
            return member.sectorSize;
        }
        uint32_t PartitionEntry::getPartitionStorage(){
            return member.sectorSize * SECTOR_BYTE_SIZE;
        }

        bool PartitionEntry::isValid(){
            return (member.status != 0x00 ? true : false);
        }
    }
}