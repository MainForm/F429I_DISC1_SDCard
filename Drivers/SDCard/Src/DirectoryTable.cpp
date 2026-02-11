#include "DirectoryTable.hpp"

#include <string.h>

namespace SD{
    DirectoryTable::DirectoryTable(uint8_t* data){
        memcpy(this->data.rawData,data,TABLE_SIZE);
    }

    uint32_t DirectoryTable::getClusterIndex(){
        return data.member.startClusterHigh << 16 | data.member.startClusterLow;
    }

    std::string DirectoryTable::getFileName(){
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

    File::Attribute DirectoryTable::getAttribution(){
        return data.member.attribute;
    }

    bool DirectoryTable::isFileNameLower(){
        return data.member.reserved[0] & 0x08;
    }
    
    bool DirectoryTable::isFileExtensionLower(){
        return data.member.reserved[0] & 0x10;
    }
}
