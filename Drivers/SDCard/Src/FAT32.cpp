#include "FAT32.hpp"
#include "DirectoryTable.hpp"
#include "LongFileName.hpp"
#include <string.h>
#include <stack>
#include <string>

namespace SD{
    Fat32::Fat32(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize)
        : _memory(memory), _startSectorIndex(startSectorIndex), _sectorSize(sectorSize)
    {
        _memory->getBlockData(data.rawData, _startSectorIndex);
    }

    void Fat32::attachMemory(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize){
        _memory = memory;
        _startSectorIndex = startSectorIndex;
        _sectorSize = sectorSize;

        _memory->getBlockData(data.rawData, _startSectorIndex);
    }

    bool Fat32::isAttached(){
        return (_memory == nullptr ? false : true);
    }

    std::string Fat32::getLabel(){
        return this->data.member.volumeLabel;
    }

    uint32_t Fat32::getDataRegionSectorIndex(){
        return _startSectorIndex + data.member.reservedSectorCount + (data.member.numberOfFATs * data.member.fatSize32);
    }

    uint32_t Fat32::getRootDirectorySectorIndex(){
        return getClusterSectorIndex(data.member.rootCluster);
    }

    uint32_t Fat32::getClusterSectorIndex(uint32_t clusterIndex){
        if(clusterIndex < 2){
            return 0;
        }

        return getDataRegionSectorIndex() + ((clusterIndex - 2) * data.member.sectorsPerCluster);
    }

    std::vector<std::string> Fat32::getFileNames(){
        std::vector<std::string> fileNames;
        std::stack<std::string> prevLFN_Names;

        uint8_t sectorBuffer[512];
        uint32_t curSectorIdx = getRootDirectorySectorIndex();
        
        _memory->getBlockData(sectorBuffer, curSectorIdx);

        for(uint8_t* curFilePtr = sectorBuffer; true ;curFilePtr += DirectoryTable::TABLE_SIZE){

            if(curFilePtr == sectorBuffer + sizeof(sectorBuffer)){
                curSectorIdx++;
                _memory->getBlockData(sectorBuffer, curSectorIdx);
                curFilePtr = sectorBuffer;
            }

            // End of folder
            if(curFilePtr[0] == '\0'){
                break;
            }

            // this file was deleted before.
            if(curFilePtr[0] == 0xE5){
                prevLFN_Names = std::stack<std::string>();
                continue;
            }

            // LFN
            if(curFilePtr[0x0B] == 0x0F){
                LongFileName curLFN(curFilePtr);

                if(curLFN.isLast() == true){
                    // clear stack
                    prevLFN_Names = std::stack<std::string>();
                }

                prevLFN_Names.push(curLFN.getFileName());
            }
            // ShortName
            else {
                DirectoryTable dt(curFilePtr);

                if(dt.getAttribution() & 
                    (
                        File::Attribute::Device |
                        File::Attribute::System |
                        File::Attribute::Hidden |
                        File::Attribute::VolumneLabel 
                    )
                ){
                    prevLFN_Names = std::stack<std::string>();
                    continue;
                }

                std::string curFileName;

                while(prevLFN_Names.empty() == false){
                    curFileName += prevLFN_Names.top();
                    prevLFN_Names.pop();
                }

                if(curFileName.size() == 0){
                    curFileName = dt.getFileName();
                }

                fileNames.push_back(curFileName);
                prevLFN_Names = std::stack<std::string>();
            }
        }

        return fileNames;
    }
}
