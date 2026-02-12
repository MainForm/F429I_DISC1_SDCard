#include "FileSystem/FAT32/DirectoryTable.hpp"

#include <string.h>

namespace FileSystem{
    namespace FAT32_Elements {
        DirectoryTable::DirectoryTable(uint8_t* data){
            memcpy(this->data.rawData,data,TABLE_SIZE);
        }

        uint32_t DirectoryTable::getStartClusterAddress() const{
            return data.member.startClusterHigh << 16 | data.member.startClusterLow;
        }

        std::string DirectoryTable::getFileName() const{
            char tempName[FILE_NAME_SIZE + 1] = "";
            size_t nameIdx = 0;

            for(size_t i = 0; i < sizeof(data.member.fileName);i++){
                if(data.member.fileName[i] == ' '){
                    break;
                }

                tempName[nameIdx] = data.member.fileName[i];
        
                if(isFileNameLower()){
                    tempName[nameIdx] += 'a' - 'A';
                }

                nameIdx++;
            }

            {
                size_t i = 0;
                tempName[nameIdx] = '.';
                nameIdx++;
                
                for(; i < sizeof(data.member.extension);i++){
                    if(data.member.extension[i] == ' '){
                        break;
                    }

                    tempName[nameIdx] = data.member.extension[i];

                    if(isFileExtensionLower()){
                        tempName[nameIdx] += 'a' - 'A';
                    }

                    nameIdx++;
                }

                if(i == 0){
                    tempName[nameIdx - 1] = '\0';
                }
            }

            return std::string(tempName);
        }

        DirectoryTable::FileAttribute DirectoryTable::getAttribution() const{
            return data.member.attribute;
        }

        uint16_t DirectoryTable::getCreateTime() const{
            return data.member.createdTime;
        }
        uint16_t DirectoryTable::getCreatedDate() const{
            return data.member.createdDate;
        }
        uint16_t DirectoryTable::getLastAccessedTime() const{
            return data.member.lastAccessedTime;
        }
        uint16_t DirectoryTable::getLastWrittenTime() const{
            return data.member.lastWrittenTime;
        }
        uint16_t DirectoryTable::getLastWrittenDate() const{
            return data.member.lastWrittenDate;
        }
        uint16_t DirectoryTable::getFileSize() const{
            return data.member.fileSize;
        }

        bool DirectoryTable::isFileNameLower() const{
            return data.member.reserved[0] & 0x08;
        }
        
        bool DirectoryTable::isFileExtensionLower() const{
            return data.member.reserved[0] & 0x10;
        }
    }
}
