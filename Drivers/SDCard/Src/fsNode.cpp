#include "fsNode.hpp"


namespace SD{
    fsNode::fsNode(std::string fileName, DirectoryTable directoryTable)
        :_fileName(fileName), 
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
}