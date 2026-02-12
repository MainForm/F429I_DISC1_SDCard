#include "FileSystem/FAT32/LongFileName.hpp"
#include "stm32_hal_legacy.h"

#include <cstdint>
#include <string.h>
#include <array>

namespace FileSystem{
    namespace FAT32_Elements{
        LongFileName::LongFileName(uint8_t* data){
            memcpy(this->data.rawData,data,BYTE_SIZE);
        }

        bool LongFileName::isLast(){
            return (data.member.sequenceNumber & 0x40);
        }

        uint8_t LongFileName::getIndex(){
            return (data.member.sequenceNumber & 0x3F);
        }

        std::string LongFileName::getFileName(){
            char tempName[NAME_SIZE + 1] = "";
            size_t curIdx = 0;

            for(size_t i = 0;i < sizeof(data.member.fileName0) / sizeof(uint16_t);i++){
                if(data.member.fileName0[i] == 0xFFFF){
                    return std::string(tempName);
                }

                tempName[curIdx] = data.member.fileName0[i];
                curIdx++;
            }

            for(size_t i = 0;i < sizeof(data.member.fileName1) / sizeof(uint16_t);i++){
                if(data.member.fileName1[i] == 0xFFFF){
                    return std::string(tempName);
                }

                tempName[curIdx] = data.member.fileName1[i];
                curIdx++;
            }


            for(size_t i = 0;i < sizeof(data.member.fileName2) / sizeof(uint16_t);i++){
                if(data.member.fileName2[i] == 0xFFFF){
                    return std::string(tempName);
                }

                tempName[curIdx] = data.member.fileName2[i];
                curIdx++;
            }

            return std::string(tempName);
        }
    }
}
