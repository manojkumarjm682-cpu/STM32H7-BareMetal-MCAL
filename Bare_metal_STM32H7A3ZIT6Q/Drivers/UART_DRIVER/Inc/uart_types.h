/******************************************************************************
 * @file    usart_types.h
 * @brief   USART Driver Type Definitions
 * @author  Manoj Kumar J M
 ******************************************************************************/

#ifndef USART_TYPES_H_
#define USART_TYPES_H_

#include <stdint.h>

/******************************************************************************
 *                              USART Channel
 *****************************************************************************/

typedef enum
{
    USART_CHANNEL_1 = 0,
    USART_CHANNEL_2,
    USART_CHANNEL_3,
    UART_CHANNEL_4,
    UART_CHANNEL_5,
    USART_CHANNEL_6,
    UART_CHANNEL_7,
    UART_CHANNEL_8

} USART_ChannelType;

/******************************************************************************
 *                              USART Mode
 *****************************************************************************/

typedef enum
{
    USART_MODE_TX = 0,
    USART_MODE_RX,
    USART_MODE_TX_RX

} USART_ModeType;

/******************************************************************************
 *                              Baud Rate
 *****************************************************************************/

typedef enum
{
    USART_BAUD_1200      = 1200U,
    USART_BAUD_2400      = 2400U,
    USART_BAUD_4800      = 4800U,
    USART_BAUD_9600      = 9600U,
    USART_BAUD_19200     = 19200U,
    USART_BAUD_38400     = 38400U,
    USART_BAUD_57600     = 57600U,
    USART_BAUD_115200    = 115200U,
    USART_BAUD_230400    = 230400U,
    USART_BAUD_460800    = 460800U,
    USART_BAUD_921600    = 921600U

} USART_BaudRateType;

/******************************************************************************
 *                              Word Length
 *****************************************************************************/

typedef enum
{
    USART_WORD_LENGTH_7 = 7,
    USART_WORD_LENGTH_8 = 8,
    USART_WORD_LENGTH_9 = 9

} USART_WordLengthType;

/******************************************************************************
 *                              Stop Bits
 *****************************************************************************/

typedef enum
{
    USART_STOP_BITS_1 = 0,
    USART_STOP_BITS_0_5,
    USART_STOP_BITS_2,
    USART_STOP_BITS_1_5

} USART_StopBitsType;

/******************************************************************************
 *                              Parity
 *****************************************************************************/

typedef enum
{
    USART_PARITY_NONE = 0,
    USART_PARITY_EVEN,
    USART_PARITY_ODD

} USART_ParityType;

/******************************************************************************
 *                              Oversampling
 *****************************************************************************/

typedef enum
{
    USART_OVERSAMPLING_16 = 0,
    USART_OVERSAMPLING_8

} USART_OversamplingType;

#endif /* USART_TYPES_H_ */
