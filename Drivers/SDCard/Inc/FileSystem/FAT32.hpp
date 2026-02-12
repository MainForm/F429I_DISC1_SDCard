#include <cstdint>
#ifdef __cplusplus

#ifndef __STM32_FAT32_H__
#define __STM32_FAT32_H__

#include <stdint.h>
#include "SDCard.hpp"
#include "FileSystem/FAT32/fsNode.hpp"
#include "FileSystem/FAT32/LongFileName.hpp"
#include "FileSystem/FAT32/File.hpp"

#include <string>

#pragma pack(push, 1)

namespace FileSystem{
    using namespace SD;
    
    class FAT32{
    public:
        using DirectoryTable    = FAT32_Elements::DirectoryTable;
        using fsNode            = FAT32_Elements::fsNode;
        using LongFileName      = FAT32_Elements::LongFileName;
        using File              = FAT32_Elements::File;

    private:
        static const uint32_t HEADER_SIZE = 512;

    private:
        SDCard* _memory = nullptr;
        uint32_t _startSectorIndex = 0;
        uint32_t _sectorSize = 0;
    
    public:
        union {
            uint8_t rawData[HEADER_SIZE];

            struct {
                /* --- BIOS Parameter Block (BPB) --- */
                uint8_t  jumpBoot[3];          // 0x00
                char     oemName[8];            // 0x03

                uint16_t bytesPerSector;        // 0x0B (usually 512)
                uint8_t  sectorsPerCluster;     // 0x0D
                uint16_t reservedSectorCount;   // 0x0E
                uint8_t  numberOfFATs;           // 0x10
                uint16_t rootEntryCount;        // 0x11 (0 for FAT32)
                uint16_t totalSectors16;        // 0x13 (unused in FAT32)
                uint8_t  media;                  // 0x15
                uint16_t fatSize16;             // 0x16 (0 for FAT32)
                uint16_t sectorsPerTrack;       // 0x18
                uint16_t numberOfHeads;          // 0x1A
                uint32_t hiddenSectors;          // 0x1C
                uint32_t totalSectors32;         // 0x20

                /* --- FAT32 Extended BPB --- */
                uint32_t fatSize32;              // 0x24
                uint16_t extFlags;               // 0x28
                uint16_t fsVersion;              // 0x2A
                uint32_t rootCluster;             // 0x2C
                uint16_t fsInfo;                  // 0x30
                uint16_t backupBootSector;        // 0x32
                uint8_t  reserved[12];            // 0x34

                /* --- Drive info --- */
                uint8_t  driveNumber;             // 0x40
                uint8_t  reserved1;               // 0x41
                uint8_t  bootSignature;           // 0x42
                uint32_t volumeID;                // 0x43
                char     volumeLabel[11];          // 0x47
                char     fileSystemType[8];        // 0x52 ("FAT32   ")

                /* --- Boot code --- */
                uint8_t  bootCode[420];            // 0x5A ~ 0x1FD

                /* --- Signature --- */
                uint16_t signature;               // 0x1FE (0xAA55)
            } member;
        } data; 
    public:
        FAT32(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize);
        FAT32() = default;
        
        void attachMemory(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize);

        bool isAttached();

        std::string getLabel();

        uint32_t getFat32RegionSectorIndex();
        uint32_t getNextClusterAddress(uint32_t clusterAddress);
        
        uint32_t getDataRegionSectorIndex();
        uint32_t getRootDirectorySectorAddress();
        uint32_t getClusterSectorAddress(uint32_t clusterAddress);

        bool getSectorData(uint32_t SectorIndex,uint8_t* data);

        std::vector<FAT32::fsNode> getFiles(std::string path = "/");
    };
}

#pragma pack(pop)

#endif  // __STM32_FAT32_H__

#endif  // __cplusplus
