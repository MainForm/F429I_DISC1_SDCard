
#include "main.h"

#include "SDCard.hpp"
#include "FAT32.hpp"

// include header for peripherals
#include "spi.h"
#include "usart.h"

// include header for CMSIS library
#include "cmsis_os.h"

// include header for standard library
#include <cstdarg>
#include <cstdint>
#include <stdio.h>
#include <string.h>

SD::SDCard sdCard(&hspi3,SPI3_CS_GPIO_Port,SPI3_CS_Pin);

extern "C"
void uprintf(UART_HandleTypeDef* huart, const char* format, ...);

extern "C"
void StartDefaultTask(void const * argument){
    if(sdCard.initialize() == false){
        uprintf(&huart1, "Failed to init sdcard\n");
        while(true);
    }

    uprintf(&huart1,"Success to init sdcard\n");

    // get all partiion info in sd card
    auto partitionInfo = sdCard.getPartitionInfo();
    
    SD::Fat32 fat32;

    for(auto& part : partitionInfo){
        switch(part.getPartitionType()){
        case SD::PartitionEntry::PartitionTypeID::FAT32_CHS:
        case SD::PartitionEntry::PartitionTypeID::FAT32_LBA:
            fat32.attachMemory(&sdCard, part.getStartSectorIndex(), part.getSectorSize());
            break;
        }

        if(fat32.isAttached() == true){
            break;
        }
    }

    if(fat32.isAttached() == false){
        uprintf(&huart1, "FAT32 partition not found\n");
        while(true);
    }

    auto fileNames = fat32.getFiles();

    for(size_t i = 0; i <fileNames.size();i++){
        uprintf(&huart1, "- %s\r\n",fileNames[i].getFileName().c_str());

        uprintf(&huart1, "\tFileSize : %d\r\n",fileNames[i].getFileSize());
        uprintf(&huart1, "\tStartClusterIndex : %d\r\n",fileNames[i].getStartClusterIndex());
        uprintf(&huart1, "\tNextClusterIndex : %d\r\n",fat32.getNextClusterIndex(fileNames[i].getStartClusterIndex()));
    }
    
    for(;;){
        osDelay(1000);
    }
}

extern "C"
void uprintf(UART_HandleTypeDef* huart, const char* format, ...)
{
    char message[64];

    va_list ap;
    va_start(ap, format);
    vsnprintf(message, sizeof(message), format, ap);
    va_end(ap);

    HAL_UART_Transmit(huart,
        reinterpret_cast<uint8_t*>(message),
        strlen(message),
        HAL_MAX_DELAY);
}
