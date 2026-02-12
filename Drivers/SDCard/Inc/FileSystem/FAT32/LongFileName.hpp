#ifdef __cplusplus

#ifndef __STM32_LFN_H__
#define __STM32_LFN_H__

#include <stdint.h>
#include <string>

#pragma pack(push, 1)

namespace FileSystem{
    
    namespace FAT32_Elements{

        class LongFileName{
        public:
            static const uint32_t BYTE_SIZE = 32;

        private:
            static const uint32_t NAME_SIZE = 13;
            
            union {
                uint8_t rawData[BYTE_SIZE];

                struct{
                    uint8_t     sequenceNumber;
                    uint16_t    fileName0[5];
                    uint8_t     attribute;        // always 0x0F
                    uint8_t     type;               // always 0x00
                    uint8_t     checkSum;
                    uint16_t    fileName1[6];
                    uint16_t    firstCluster;      // always 0x0000
                    uint16_t    fileName2[2];
                } member;
            } data;

        public:
            LongFileName(uint8_t* data);
            
            bool isLast();
            uint8_t getIndex();
            std::string getFileName();
        };
    }
}

#pragma pack(pop)

#endif  // __STM32_FAT32_H__

#endif  // __cplusplus
