#include "fsNode.hpp"

#include "FAT32.hpp"

namespace SD{
    fsNode::fsNode(Fat32& volume, std::string path, std::string fileName,const DirectoryTable& directoryTable)
        :_volume(volume),
        _fileName(fileName), 
        _path(path),
        _attribution(directoryTable.getAttribution()),
        _createdTime(directoryTable.getCreateTime()),
        _createdDate(directoryTable.getCreatedDate()),
        _lastAccessedTime(directoryTable.getLastAccessedTime()),
        _startClusterIndex(directoryTable.getClusterIndex()),
        _lastWrittenTime(directoryTable.getLastWrittenTime()),
        _lastWrittenDate(directoryTable.getLastWrittenDate()),
        _fileSize(directoryTable.getFileSize())
    {

    }

    std::string fsNode::getFileName(){
        return _fileName;
    }

    uint32_t fsNode::getStartClusterIndex(){
        return _startClusterIndex;
    }

    uint32_t fsNode::getFileSize(){
        return _fileSize;
    }
}