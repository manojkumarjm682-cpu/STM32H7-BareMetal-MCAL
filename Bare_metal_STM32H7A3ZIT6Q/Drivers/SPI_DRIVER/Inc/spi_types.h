#ifndef SPI_TYPES_H
#define SPI_TYPES_H

#include <stdint.h>

/* SPI Channel */
typedef enum
{
    SPI_CHANNEL_1 = 0,
    SPI_CHANNEL_2,
    SPI_CHANNEL_3,
    SPI_CHANNEL_4,
    SPI_CHANNEL_5,
    SPI_CHANNEL_6

} SPI_ChannelType;


/* SPI Operating Mode */
typedef enum
{
    SPI_MODE_MASTER = 0,
    SPI_MODE_SLAVE

} SPI_ModeType;


/* SPI Baud Rate Prescaler */
typedef enum
{
    SPI_BAUDRATE_DIV2 = 0,
    SPI_BAUDRATE_DIV4,
    SPI_BAUDRATE_DIV8,
    SPI_BAUDRATE_DIV16,
    SPI_BAUDRATE_DIV32,
    SPI_BAUDRATE_DIV64,
    SPI_BAUDRATE_DIV128,
    SPI_BAUDRATE_DIV256

} SPI_BaudRateType;


/* SPI Clock Polarity */
typedef enum
{
    SPI_CLOCK_POLARITY_LOW = 0,
    SPI_CLOCK_POLARITY_HIGH

} SPI_ClockPolarityType;


/* SPI Clock Phase */
typedef enum
{
    SPI_CLOCK_PHASE_1EDGE = 0,
    SPI_CLOCK_PHASE_2EDGE

} SPI_ClockPhaseType;


/* SPI Data Size - DSIZE[4:0] encoding */
typedef enum
{
    SPI_DATA_SIZE_8BIT  = 7U,   /* 00111: 8-bit data frame */
    SPI_DATA_SIZE_16BIT = 15U   /* 01111: 16-bit data frame */

} SPI_DataSizeType;


/* SPI First Bit */
typedef enum
{
    SPI_FIRSTBIT_MSB = 0,
    SPI_FIRSTBIT_LSB

} SPI_FirstBitType;


/* Result returned by SPI API functions. */
typedef enum
{
    SPI_STATUS_OK = 0,
    SPI_STATUS_ERROR,
    SPI_STATUS_TIMEOUT
} SPI_StatusType;

/* Internal/driver lifecycle state, if needed. */
typedef enum
{
    SPI_STATE_UNINIT = 0,
    SPI_STATE_IDLE,
    SPI_STATE_BUSY
} SPI_StateType;


/* SPI FIFO Threshold */
typedef enum
{
    SPI_FIFO_THRESHOLD_1_DATA  = 0U,
    SPI_FIFO_THRESHOLD_2_DATA  = 1U,
    SPI_FIFO_THRESHOLD_3_DATA  = 2U,
    SPI_FIFO_THRESHOLD_4_DATA  = 3U,
    SPI_FIFO_THRESHOLD_5_DATA  = 4U,
    SPI_FIFO_THRESHOLD_6_DATA  = 5U,
    SPI_FIFO_THRESHOLD_7_DATA  = 6U,
    SPI_FIFO_THRESHOLD_8_DATA  = 7U,
    SPI_FIFO_THRESHOLD_9_DATA  = 8U,
    SPI_FIFO_THRESHOLD_10_DATA = 9U,
    SPI_FIFO_THRESHOLD_11_DATA = 10U,
    SPI_FIFO_THRESHOLD_12_DATA = 11U,
    SPI_FIFO_THRESHOLD_13_DATA = 12U,
    SPI_FIFO_THRESHOLD_14_DATA = 13U,
    SPI_FIFO_THRESHOLD_15_DATA = 14U,
    SPI_FIFO_THRESHOLD_16_DATA = 15U
} SPI_FifoThresholdType;

#define SPI_CS_PIN 6u

#define SPI_TIMEOUT (1000000UL)
#define SPI_STATUS_TIMEOUT E_NOT_OK

#define E_OK 0
#define E_NOT_OK 1

typedef enum
{
    SPI_RESULT_OK = 0,
    SPI_RESULT_ERROR,
    SPI_RESULT_TIMEOUT
} SPI_ReturnType;

#endif /* SPI_TYPES_H */