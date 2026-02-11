#ifdef __cplusplus

#ifndef __STM32_FSNODE_H__
#define __STM32_FSNODE_H__

#include <stdint.h>
#include <string>
#include "DirectoryTable.hpp"
#include "FileCommon.hpp"

namespace SD{
    class fsNode{
    private:
        std::string     _fileName;    
        std::string     _path = "/";

        File::Attribute _attribution;
        uint16_t        _createdTime;
        uint16_t        _createdDate;
        uint16_t        _lastAccessedTime;
        uint16_t        _startClusterIndex;
        uint16_t        _lastWrittenTime;
        uint16_t        _lastWrittenDate;
        uint32_t        _fileSize;
    public:
        fsNode(std::string fileName, DirectoryTable directoryTable);
    };
}

#endif  // __STM32_FSNODE_H__

#endif  // __cplusplus
