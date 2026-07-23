#include "uart_cfg.h"

const USART_ConfigType USART_Config[] =
{
    /* USART1 */
    {
        .Channel       = USART_CHANNEL_1,
        .BaudRate      = USART_BAUD_115200,
        .WordLength    = USART_WORD_LENGTH_8,
        .StopBits      = USART_STOP_BITS_1,
        .Parity        = USART_PARITY_NONE,
        .Mode          = USART_MODE_TX_RX,
        .Oversampling  = USART_OVERSAMPLING_16
    },

    /* USART3 */
    {
        .Channel       = USART_CHANNEL_3,
        .BaudRate      = USART_BAUD_115200,
        .WordLength    = USART_WORD_LENGTH_8,
        .StopBits      = USART_STOP_BITS_1,
        .Parity        = USART_PARITY_NONE,
        .Mode          = USART_MODE_TX_RX,
        .Oversampling  = USART_OVERSAMPLING_16
    }
};

const uint8_t USART_NumberOfChannels = 2;
