#ifndef USART_CFG_H_
#define USART_CFG_H_

#include "uart_types.h"

typedef struct
{
    USART_ChannelType        Channel;
    USART_BaudRateType       BaudRate;
    USART_WordLengthType     WordLength;
    USART_StopBitsType       StopBits;
    USART_ParityType         Parity;
    USART_ModeType           Mode;
    USART_OversamplingType   Oversampling;

} USART_ConfigType;

extern const USART_ConfigType USART_Config[];

extern const uint8_t USART_NumberOfChannels;

#endif /* USART_CFG_H_ */
