#ifndef SPI_CFG_H
#define SPI_CFG_H

#include <stdint.h>
#include "spi_types.h"

typedef struct
{
    SPI_ChannelType       Channel;
    SPI_ModeType          Mode;
    SPI_BaudRateType      BaudRate;
    SPI_ClockPolarityType ClockPolarity;
    SPI_ClockPhaseType    ClockPhase;
    SPI_DataSizeType      DataSize;
    SPI_FirstBitType      FirstBit;
    SPI_FifoThresholdType FifoThreshold;

} SPI_ConfigType;

extern const SPI_ConfigType SPI_Config[];
extern const uint8_t SPI_NumberOfChannels;

#endif