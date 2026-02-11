#ifdef __cplusplus

#ifndef __STM32_DIRECTORY_TABLE_H__
#define __STM32_DIRECTORY_TABLE_H__

#include <stdint.h>
#include <string>

#include "FileCommon.hpp"

#pragma pack(push, 1)

namespace SD{
    class DirectoryTable{
    public:
        static const uint32_t TABLE_SIZE = 32;
        static const uint32_t FILE_NAME_SIZE = 12;
    private:
        union {
            uint8_t rawData[TABLE_SIZE];

            struct{
                char            fileName[8];
                char            extension[3];
                File::Attribute attribute;
                uint8_t         reserved[2];
                uint16_t        createdTime;
                uint16_t        createdDate;
                uint16_t        lastAccessedTime;
                uint16_t        startClusterHigh;
                uint16_t        lastWrittenTime;
                uint16_t        lastWrittenDate;
                uint16_t        startClusterLow;
                uint32_t        fileSize;
            } member;
        } data;

    public:
        DirectoryTable(uint8_t* data);

        uint32_t getClusterIndex() const;
        std::string getFileName() const;
        File::Attribute getAttribution() const;
        
        uint16_t getCreateTime() const;
        uint16_t getCreatedDate() const;
        uint16_t getLastAccessedTime() const; 
        uint16_t getLastWrittenTime() const;
        uint16_t getLastWrittenDate() const;
        uint16_t getFileSize() const;
        
        bool isFileNameLower() const;
        bool isFileExtensionLower() const;
    };
}

#pragma pack(pop)

#endif  // __STM32_FAT32_H__

#endif  // __cplusplus
