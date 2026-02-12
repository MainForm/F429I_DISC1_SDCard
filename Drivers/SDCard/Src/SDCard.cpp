#include "SDCard.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace SD{
    // Private Method
    using namespace PartitionScheme;

    inline 
    void SDCard::setCSPin(GPIO_PinState state){
        HAL_GPIO_WritePin(_CSPort, _CSPin, state);
    }

    inline
    void SDCard::sendData(uint8_t data){
        HAL_SPI_Transmit(_hspi,&data,1,HAL_MAX_DELAY);
    }

    inline
    uint8_t SDCard::recvData(){
        // In SPI master mode, clock out 0xFF while reading so DI stays high.
        uint8_t txData = 0xFF;
        uint8_t data = 0xFF;
        HAL_SPI_TransmitReceive(_hspi, &txData, &data, 1, HAL_MAX_DELAY);

        return data;
    }

    bool SDCard::waitForReady(){
        for(uint32_t i = 0; i < 0xFFFF;i++){
            if(recvData() == 0xFF){
                return true;
            }
        }

        return false;
    }

    void SDCard::sendCommand(Command command, std::array<uint8_t,4> args){
        uint8_t CheckSum = 0xFF;

        if(waitForReady() == false){
            return;
        }

        switch(command){
        case Command::CMD0:
            CheckSum = 0x95;
            args.fill(0x00);
            break;
        case Command::CMD8:
            CheckSum = 0x87;
            break;
        default:
            break;
        }

        std::array<uint8_t,6> transData = { { command, args[0],args[1],args[2],args[3],CheckSum}};
        transData[0] |= 0x40;

        HAL_SPI_Transmit(_hspi, transData.data(), transData.size(), HAL_MAX_DELAY);
    }

    void SDCard::sendCommand(Command command, uint32_t args){
        sendCommand(command,{
            static_cast<uint8_t>((args >> 24) & 0xFF),
            static_cast<uint8_t>((args >> 16) & 0xFF), 
            static_cast<uint8_t>((args >> 8)  & 0xFF), 
            static_cast<uint8_t>(args & 0xFF)
        });
    }

    bool SDCard::sendAppCommand(AppCommand command, std::array<uint8_t,4> args){
        sendCommand(Command::CMD55, {});

        if(recvResponse(R1, 0xFFFF)[0] > 0x01){
            return false;
        }

        sendCommand(static_cast<Command>(command), args);
        return true;
    }

    std::vector<uint8_t> SDCard::recvResponse(Response response, uint32_t tryCount){
        std::vector<uint8_t> resData(RES_ARRAY_LEN[response]);

        if(resData.size() == 0){
            return resData;
        }

        uint8_t data = 0xFF;

        while(true){
            data = recvData();

            if((data & 0x80) == 0x00){
                break;
            }

            if(tryCount == 0){
                return std::vector<uint8_t>{0x80};
            }
            tryCount--;
        }

        resData[0] = data;

        for(size_t i = 1; i < resData.size();i++){
            resData[i] = recvData();
        }

        return resData;
    }
    
    // Public Method
    SDCard::SDCard(SPI_HandleTypeDef* hspi, GPIO_TypeDef* hChipSelectPort, uint16_t ChipSelectPin)
        :_hspi(hspi),_CSPort(hChipSelectPort),_CSPin(ChipSelectPin)
    {

    }

    // refer from Part1_Physical_Layer_Simplified_Specification_Ver9.00
    bool SDCard::initialize(){
        bool bFail = false;

        // PowerOn Process : send 74 clock to SD card by SCK pin while CS pin is HIGH
        // Figure 6-4
        setCSPin(GPIO_PIN_SET);
        
        for(size_t i = 0;i < 10;i++){
            sendData(0xFF);
        }
        HAL_Delay(1);

        // Send CMD0 command to set SPI mode
        // Figure 7-2
        
        setCSPin(GPIO_PIN_RESET);

        do {

            sendCommand(Command::CMD0, {});
            
            { // CMD0 명령어를 통해 SPI 모드 진입
                std::vector<uint8_t> data = recvResponse(CMD_RESPONSE[Command::CMD0], 0xFF);
                    
                if(data[0] != ResponseState::IDLE_STATE){
                    bFail = true;

                    break;
                }
            }

            { // CMD8 명령어를 통해 버전 확인
                sendCommand(Command::CMD8, {0x00,0x00,0x01,0xAA});

                std::vector<uint8_t> data = recvResponse(CMD_RESPONSE[Command::CMD8], 0xFF);

                if(data[0] & ILLEGAL_COMMAND){
                    _version = Version::Ver1_SD;
                }
                else{
                    _version = Version::Ver2_SD;

                    if(data[3] != 0x01 || data[4] != 0xAA){
                        bFail = true;
                        break;
                    }
                }
            }

            
            { // ACMD41 명령어를 통해 
                for(uint32_t tryACMD41 = 0; tryACMD41 < 0xFFF;tryACMD41++){

                    while(
                        sendAppCommand(AppCommand::ACMD41, {
                            static_cast<uint8_t>( _version == Version::Ver1_SD ? 0x00 : 0x40) ,
                            0x00 ,
                            0x00 ,
                            0x00
                        }) != true);

                    std::vector<uint8_t> recv = recvResponse(Response::R1, 0xFF);
                    
                    if(recv[0] == 0x00){
                        break;
                    }

                    if(tryACMD41 == 0xFFF - 1){
                        bFail = true;
                    }
                }
            }


            { // CMD58을 통해 SD카드가 SD 인지 SDHC인지 확인
                if(_version == Version::Ver2_SD){
                    sendCommand(Command::CMD58, {});

                    std::vector<uint8_t> data = recvResponse(Response::R3, 0xFF);
                    
                    if((data[1] & 0xC0) == 0xC0){
                        _version = Version::Ver2_SDHC;
                    }
                }
            }
        }while(false);

        setCSPin(GPIO_PIN_SET);
        sendData(0xFF);

        return !bFail;
    }

    SDCard::Version SDCard::getVersion() const{
        return _version;
    }

    bool SDCard::setBlockSize(uint32_t blockSize){
        // blockLength can not be set over 512.
        if(blockSize > BLOCK_SIZE_MAX){
            return false;
        }

        setCSPin(GPIO_PIN_RESET);

        sendCommand(Command::CMD16, blockSize);

        uint8_t r1 = recvResponse(Response::R1, 0xFF)[0];

        if(r1 != 0x00){
            setCSPin(GPIO_PIN_SET);
            return false;
        }

        setCSPin(GPIO_PIN_SET);
        return true;
    }

    bool SDCard::getBlockData(uint8_t* destination,uint32_t address){

        setCSPin(GPIO_PIN_RESET);

        const uint32_t readAddress = (_version == Version::Ver2_SDHC) ? address : (address * _blockSize);
        sendCommand(Command::CMD17, readAddress);

        if(recvResponse(Response::R1, 0xFF)[0] != 0x00){
            setCSPin(GPIO_PIN_SET);
            return false;
        }

        while(recvData() != 0xFE);

        for(uint32_t i = 0;i < _blockSize;i++){
            destination[i] = recvData();
        }

        // volatile uint16_t crc = recvData() << 8 | recvData();

        // Ignore CRC value
        recvData();
        recvData();

        setCSPin(GPIO_PIN_SET);

        return true;
    }


    std::vector<MBR::PartitionEntry> SDCard::getPartitionInfo(){
        std::vector<MBR::PartitionEntry> paritionsInfo;

        uint8_t LBA0[BLOCK_SIZE_MAX];

        getBlockData(LBA0, 0);

        for(size_t address = MBR::PartitionEntry::START_ADDRESS; 
            address < MBR::PartitionEntry::START_ADDRESS + (MBR::PartitionEntry::BYTE_SIZE * MBR::PartitionEntry::PARTITION_COUNT_MAX);
            address += MBR::PartitionEntry::BYTE_SIZE)
        {
            MBR::PartitionEntry curPartition((uint8_t*)(LBA0 + address));

            if(curPartition.isValid() == true){
                paritionsInfo.push_back(curPartition);
            }
        }

        return paritionsInfo;
    }
}
