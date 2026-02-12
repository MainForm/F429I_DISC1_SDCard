#ifdef __cplusplus

#ifndef __STM32_FSNODE_H__
#define __STM32_FSNODE_H__

#include <stdint.h>
#include <string>
#include "FileSystem/FAT32/DirectoryTable.hpp"


namespace FileSystem{
    class FAT32;

    namespace FAT32_Elements{
        class fsNode{
        protected:
            FAT32& _volume;

            std::string     _fileName;    
            const std::string     _path = "/";

            DirectoryTable _direcotryTable;
            
            uint32_t getStartClusterAddress();
        public:
            fsNode(FAT32& volume,std::string path, std::string fileName,const FAT32_Elements::DirectoryTable& directoryTable);
            fsNode(const fsNode& other);

            std::string getFileName();
            uint32_t getFileSize();
        };

        
    }
}

#endif  // __STM32_FSNODE_H__

#endif  // __cplusplus
