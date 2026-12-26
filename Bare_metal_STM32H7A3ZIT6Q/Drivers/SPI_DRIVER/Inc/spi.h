#ifndef SPI_H
#define SPI_H

#include "spi_types.h"
/******************************************************************************
 *                              SPI Data Size
 *****************************************************************************/

#define SPI_DATA_SIZE_8BIT           7U
#define SPI_DATA_SIZE_16BIT          15U
#define SPI_DATA_SIZE_32BIT          31U


/******************************************************************************
 *                              SPI FIFO Threshold
 *****************************************************************************/

#define SPI_FIFO_THRESHOLD_1         0U


/******************************************************************************
 *                              SPI Baud Rate
 *****************************************************************************/

#define SPI_BAUD_DIV2                0U
#define SPI_BAUD_DIV4                1U
#define SPI_BAUD_DIV8                2U
#define SPI_BAUD_DIV16               3U
#define SPI_BAUD_DIV32               4U
#define SPI_BAUD_DIV64               5U
#define SPI_BAUD_DIV128              6U
#define SPI_BAUD_DIV256              7U



#define SPI_CR1_SPE             (1UL << 0U)
#define SPI_CR1_CSTART          (1UL << 9U)

#define SPI_SR_RXP              (1UL << 0U)
#define SPI_SR_TXP              (1UL << 1U)
#define SPI_SR_EOT              (1UL << 3U)

#define SPI_IFCR_EOTC           (1UL << 3U)

#define SPI_CR2_TSIZE_MASK      (0xFFFFUL)

#define SPI_TIMEOUT             (1000000UL)


void SPI_init(void);
void SPI_dinit(void);

SPI_StatusType SPI_Transmit(uint32_t Channel, uint8_t Data);
SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data);

SPI_ReturnType SPI_TransmitReceive(uint32_t Channel,
                                   uint8_t TxData,
                                   uint8_t *RxData);
                                   typedef struct
{
    uint32_t CR1;
    uint32_t CR2;
    uint32_t CFG1;
    uint32_t CFG2;
    uint32_t SR;
} SPI_RegisterSnapshotType;
SPI_StatusType SPI_GetRegisterSnapshot(
    uint32_t Channel,
    SPI_RegisterSnapshotType *Snapshot);
#endif