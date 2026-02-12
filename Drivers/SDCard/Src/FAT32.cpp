#include "FileSystem/FAT32.hpp"
#include "FileSystem/FAT32/DirectoryTable.hpp"
#include "FileSystem/FAT32/LongFileName.hpp"
#include <cstdint>
#include <string.h>
#include <stack>
#include <string>

namespace FileSystem{
    using namespace SD;

    FAT32::FAT32(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize)
        : _memory(memory), _startSectorIndex(startSectorIndex), _sectorSize(sectorSize)
    {
        _memory->getBlockData(data.rawData, _startSectorIndex);
    }

    void FAT32::attachMemory(SDCard* memory,uint32_t startSectorIndex,uint32_t sectorSize){
        _memory = memory;
        _startSectorIndex = startSectorIndex;
        _sectorSize = sectorSize;

        _memory->getBlockData(data.rawData, _startSectorIndex);
    }

    bool FAT32::isAttached(){
        return (_memory == nullptr ? false : true);
    }

    std::string FAT32::getLabel(){
        return this->data.member.volumeLabel;
    }

    uint32_t FAT32::getFat32RegionSectorIndex(){
        return _startSectorIndex + data.member.reservedSectorCount;
    }

    uint32_t FAT32::getNextClusterAddress(uint32_t clusterAddress){
        // we know that bytes per sector must be 512
        uint32_t sectorIndex = getFat32RegionSectorIndex() + (clusterAddress >> 7);

        uint32_t clusterStates[0x80];

        _memory->getBlockData(reinterpret_cast<uint8_t*>(clusterStates), sectorIndex);
        
        return (uint32_t)clusterStates[clusterAddress & 0x7F];
    }

    uint32_t FAT32::getDataRegionSectorIndex(){
        return _startSectorIndex + data.member.reservedSectorCount + (data.member.numberOfFATs * data.member.fatSize32);
    }

    uint32_t FAT32::getRootDirectorySectorAddress(){
        return getClusterSectorAddress(data.member.rootCluster);
    }

    uint32_t FAT32::getClusterSectorAddress(uint32_t clusterAddress){
        if(clusterAddress < 2){
            return 0;
        }

        return getDataRegionSectorIndex() + ((clusterAddress - 2) * data.member.sectorsPerCluster);
    }

    std::vector<FAT32_Elements::fsNode> FAT32::getFiles(std::string path){
        std::vector<FAT32_Elements::fsNode> files;
        std::stack<std::string> prevLFN_Names;

        uint8_t sectorBuffer[512];
        uint32_t curSectorIdx = getRootDirectorySectorAddress();
        
        _memory->getBlockData(sectorBuffer, curSectorIdx);

        for(uint8_t* curFilePtr = sectorBuffer; true ;curFilePtr += FAT32::DirectoryTable::TABLE_SIZE){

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
                FAT32_Elements::LongFileName curLFN(curFilePtr);

                if(curLFN.isLast() == true){
                    // clear stack
                    prevLFN_Names = std::stack<std::string>();
                }

                prevLFN_Names.push(curLFN.getFileName());
            }
            // ShortName
            else {
                FAT32::DirectoryTable dt(curFilePtr);

                if(dt.getAttribution() & 
                    (
                        FAT32::DirectoryTable::Device |
                        FAT32::DirectoryTable::System |
                        FAT32::DirectoryTable::Hidden |
                        FAT32::DirectoryTable::VolumneLabel 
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

                files.push_back(FAT32_Elements::fsNode(*this,path, curFileName,dt));
                prevLFN_Names = std::stack<std::string>();
            }
        }

        return files;
    }

    bool FAT32::getSectorData(uint32_t SectorIndex,uint8_t* data){
        return _memory->getBlockData(data, SectorIndex);;
    }
}
