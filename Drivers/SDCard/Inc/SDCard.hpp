#ifdef __cplusplus

#ifndef __STM32_SDCARD_H__
#define __STM32_SDCARD_H__

#include "main.h"
#include "PartitionScheme/MBR.hpp"

#include <array>
#include <vector>

namespace SD {
    using namespace PartitionScheme;

    class SDCard{
    public:
        static const uint32_t BLOCK_SIZE_MAX = 512;
    private:

        enum Command : uint8_t{
            CMD0    = 0,
            CMD1    = 1,
            CMD8    = 8,

            CMD16   = 16,
            CMD17   = 17,
            CMD55   = 55,

            CMD58   = 58,
        };

        enum AppCommand : uint8_t {
            ACMD41  = 41,
        };

        enum Response : uint8_t{
            None    = 0,
            R1      = 1,
            R1b     = 2,
            R2      = 3,
            R3      = 4,
            R4      = 5,
            R5      = 6,
            R7      = 7,
        };

        enum Version : uint8_t{
            Ver1_SD     = 1,    // Version 1.xx Standard
            Ver2_SD     = 2,    // Version 2.xx Standard
            Ver2_SDHC   = 3,    // Version 2.xx Standard High Capacity
        };

        const std::array<Response,59> CMD_RESPONSE = {
            R1,     //CMD0,
            R1,     //CMD1,
            None,
            None,
            None,
            None,
            R1,     //CMD6
            None,
            R7,     //CMD8
        }; 

        const std::array<uint8_t,8> RES_ARRAY_LEN = {
            0,      // None
            1,      // R1
            1,      // R1b
            2,      // R2
            5,      // R3
            0,      // R4
            0,      // R5
            5,      // R7
        };

        enum ResponseState : uint8_t {
            IDLE_STATE              = 0x01,
            ERASE_RESET             = 0x02,
            ILLEGAL_COMMAND         = 0x04,
            COM_CRC_ERROR           = 0x08,
            ERASE_SEQUENCE_ERROR    = 0x10,
            ADDRESS_ERROR           = 0x20,
            PARAMETER_ERROR         = 0x40,
        };

    private:
        SPI_HandleTypeDef* _hspi = nullptr;
        GPIO_TypeDef* _CSPort = nullptr;
        uint16_t _CSPin = 0;

        bool _isConnected = false;

        Version _version = Version::Ver1_SD;

        uint32_t _blockSize = 512;

        inline 
        void setCSPin(GPIO_PinState state);

        inline
        void sendData(uint8_t data);

        inline
        uint8_t recvData();

        bool waitForReady();

        void sendCommand(Command command, std::array<uint8_t,4> args);
        void sendCommand(Command command, uint32_t args);

        bool sendAppCommand(AppCommand command, std::array<uint8_t,4> args);

        std::vector<uint8_t> recvResponse(Response respons,uint32_t tryCount);
    public:
        SDCard(SPI_HandleTypeDef* hspi, GPIO_TypeDef* hChipSelectPort, uint16_t ChipSelectPin);

        bool initialize();

        Version getVersion() const;

        bool setBlockSize(uint32_t blockSize = BLOCK_SIZE_MAX);

        bool getBlockData(uint8_t* destination, uint32_t address);
    public:
        std::vector<MBR::PartitionEntry> getPartitionInfo();
    };
}

#endif // __STM32_SDCARD_H__

#endif // __cplusplus
