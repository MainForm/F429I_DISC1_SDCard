#include "FileSystem/FAT32/File.hpp"
#include <cstdint>
#include "FileSystem/FAT32.hpp"

// Sector size : 512 bytes      (0b0000 0010 0000 0000)
#define GET_LBA(byteIndex)      (byteIndex >> 9)
// Cluster size : 64 secters    (0b1000 0000 0000 0000)
#define GET_CLUSTER(byteIndex)  (byteIndex >> 15)

namespace FileSystem{
    namespace FAT32_Elements{
        File::File(const fsNode& FileNode) 
            : fsNode(FileNode), _index(0)
        {
            _clusterCache.push_back(getStartClusterAddress());   
        }

        std::vector<uint8_t> File::read(uint32_t size){
            if(_index >= getFileSize() || size == 0){
                return std::vector<uint8_t>();
            }

            uint32_t remainSize = getFileSize() - _index;
            if(size > remainSize){
                size = remainSize;
            }

            std::vector<uint8_t> readData;
            readData.reserve(size);

            while(readData.size() < size){
                uint32_t clusterIdx = GET_CLUSTER(_index);

                while(_clusterCache.size() <= clusterIdx){
                    uint32_t lastClusterAddress = (_clusterCache.empty() == true ? getStartClusterAddress() : _clusterCache.back());

                    _clusterCache.push_back(_volume.getNextClusterAddress(lastClusterAddress));
                }

                uint32_t curClusterAddress =  _clusterCache[clusterIdx];
                uint32_t curSectorAddress = _volume.getClusterSectorAddress(curClusterAddress) + (GET_LBA(_index) & 0x3F);
                
                uint8_t sectorData[512];

                if(_volume.getSectorData(curSectorAddress, sectorData) == false){
                    return readData;
                }

                uint32_t curByteIndex = _index & 0x1FF;
                uint32_t remainSectorSize = sizeof(sectorData) - curByteIndex;
                uint32_t remainReadSize = size - readData.size();
                uint32_t readSize = (remainSectorSize < remainReadSize ? remainSectorSize : remainReadSize);

                readData.insert(readData.end(), sectorData + curByteIndex, sectorData + curByteIndex + readSize);
                _index += readSize;
            }

            return readData;
        }

        uint32_t File::tell() {
            return _index;
        }
    }
}
