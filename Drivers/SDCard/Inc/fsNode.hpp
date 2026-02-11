#ifdef __cplusplus

#ifndef __STM32_FSNODE_H__
#define __STM32_FSNODE_H__

#include <stdint.h>
#include <string>
#include "FileCommon.hpp"
#include "DirectoryTable.hpp"


namespace SD{
    class Fat32;

    class fsNode{
    private:
        Fat32& _volume;

        std::string     _fileName;    
        const std::string     _path = "/";

        uint32_t        _index;

        File::Attribute _attribution;
        uint16_t        _createdTime;
        uint16_t        _createdDate;
        uint16_t        _lastAccessedTime;
        uint32_t        _startClusterIndex;
        uint16_t        _lastWrittenTime;
        uint16_t        _lastWrittenDate;
        uint32_t        _fileSize;
    public:
        fsNode(Fat32& volume,std::string path, std::string fileName,const DirectoryTable& directoryTable);

        std::string getFileName();
        uint32_t getStartClusterIndex();
        uint32_t getFileSize();
        
    };
}

#endif  // __STM32_FSNODE_H__

#endif  // __cplusplus
