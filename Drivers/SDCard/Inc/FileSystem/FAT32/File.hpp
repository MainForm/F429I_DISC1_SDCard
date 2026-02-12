#ifdef __cplusplus

#ifndef __STM32_FAT32_FILE_H__
#define __STM32_FAT32_FILE_H__

#include <stdint.h>
#include <string>
#include <vector>
#include "FileSystem/FAT32/fsNode.hpp"

namespace FileSystem{
    namespace FAT32_Elements{
        class File : public fsNode{
        private:
            uint32_t _index;

            std::vector<uint32_t> _clusterCache;

        public:
            File(const fsNode& FileNode);

            std::vector<uint8_t> read(uint32_t size);
            
            inline
            uint32_t seek(const uint32_t& target);

            inline
            uint32_t tell();
        };
    }

}

#endif  // __STM32_FSNODE_H__

#endif  // __cplusplus
