#ifdef __cplusplus

#ifndef __STM32_DIRECTORY_TABLE_H__
#define __STM32_DIRECTORY_TABLE_H__

#include <stdint.h>
#include <string>

#pragma pack(push, 1)

namespace FileSystem{
    namespace FAT32_Elements{
        class DirectoryTable{
        public:
            enum FileAttribute : uint8_t {
                ReadOnly        = 0x01,
                Hidden          = 0x02,
                System          = 0x04,
                VolumneLabel    = 0x08,
                Directory       = 0x10,
                Archive         = 0x20,
                Device          = 0x40,

                LongFileName    = 0x0F,
            };

            static const uint32_t TABLE_SIZE = 32;
            static const uint32_t FILE_NAME_SIZE = 12;
        private:
            union {
                uint8_t rawData[TABLE_SIZE];

                struct{
                    char            fileName[8];
                    char            extension[3];
                    FileAttribute   attribute;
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
            DirectoryTable(const DirectoryTable& other) = default;

            uint32_t getStartClusterAddress() const;
            std::string getFileName() const;
            FileAttribute getAttribution() const;
            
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
}

#pragma pack(pop)

#endif  // __STM32_FAT32_H__

#endif  // __cplusplus
