#include "FileSystem/FAT32/fsNode.hpp"
#include "FileSystem/FAT32.hpp"

namespace FileSystem{
    namespace FAT32_Elements{
        fsNode::fsNode(FAT32& volume, std::string path, std::string fileName,const FAT32_Elements::DirectoryTable& directoryTable)
            :_volume(volume),
            _fileName(fileName), 
            _path(path),
            _direcotryTable(directoryTable)
        {

        }

        fsNode::fsNode(const fsNode& other)
            : fsNode(other._volume,other._path, other._fileName,other._direcotryTable)
        {

        }

        std::string fsNode::getFileName(){
            return _fileName;
        }

        uint32_t fsNode::getStartClusterAddress(){
            return _direcotryTable.getStartClusterAddress();
        }

        uint32_t fsNode::getFileSize(){
            return _direcotryTable.getFileSize();
        }
    }
}
