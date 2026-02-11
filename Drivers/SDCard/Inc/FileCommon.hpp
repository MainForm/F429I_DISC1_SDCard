#ifdef __cplusplus

#ifndef __STM32_SD_COMMON_H__
#define __STM32_SD_COMMON_H__

namespace SD{
    namespace File {
        enum Attribute : uint8_t {
            ReadOnly        = 0x01,
            Hidden          = 0x02,
            System          = 0x04,
            VolumneLabel    = 0x08,
            Directory       = 0x10,
            Archive         = 0x20,
            Device          = 0x40,

            LongFileName    = 0x0F,
        };
    }
}


#endif // __STM32_SD_COMMON_H__

#endif // __cplusplus