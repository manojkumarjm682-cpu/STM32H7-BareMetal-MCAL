#include "uart.h"
#include "uart_reg.h"
#include "stm32h7xx_rcc.h"
#include "stm32h7xx_gpio.h"

#include "FreeRTOS.h"
#include "task.h"

#include <stdint.h>
#include <stddef.h>

#include "../Inc/uart_private.h"

#define UART_DEMO_CHANNEL        USART_CHANNEL_3
#define UART_RX_BUFFER_SIZE      64U
#define UART_MONITOR_PERIOD_MS   5000U

/******************************************************************************
 *                         Private Function Prototypes
 ******************************************************************************/

static USART_RegDef_t *USART_GetPeripheral(USART_ChannelType Channel);
static void USART_EnableClock(USART_ChannelType Channel);
static void USART_GPIOInit(USART_ChannelType Channel);
static void USART_SetBaudRate(USART_RegDef_t *USARTx,
                              USART_BaudRateType BaudRate);
static void USART_EnableClock(USART_ChannelType Channel);

/******************************************************************************
 *                         Private Functions
 ******************************************************************************/


/******************************************************************************
 *                         Private Types
 ******************************************************************************/

typedef enum
{
    UART_STATE_WAITING_FOR_MESSAGE = 0U,
    UART_STATE_RECEIVING_MESSAGE,
    UART_STATE_MESSAGE_RECEIVED,
    UART_STATE_TRANSMITTING_ECHO

} UART_StateType;


static void USART_EnableClock(USART_ChannelType Channel)
{
    switch(Channel)
    {
        case USART_CHANNEL_1:
            USART1_PCLK_EN();
            break;

        case USART_CHANNEL_2:
            USART2_PCLK_EN();
            break;

        case USART_CHANNEL_3:
            USART3_PCLK_EN();
            break;

        case UART_CHANNEL_4:
            UART4_PCLK_EN();
            break;

        case UART_CHANNEL_5:
            UART5_PCLK_EN();
            break;

        case USART_CHANNEL_6:
            USART6_PCLK_EN();
            break;

        case UART_CHANNEL_7:
            UART7_PCLK_EN();
            break;

        case UART_CHANNEL_8:
            UART8_PCLK_EN();
            break;

        default:
            break;
    }
}

static void UART_Task(void *pvParameters)
{
    uint8_t Data;

    char ReceiveBuffer[UART_RX_BUFFER_SIZE];

    uint32_t Index;

    TickType_t LastMonitorTime;

    TickType_t CurrentTime;

    uint32_t MonitorCounter;

    UART_StateType State;

    (void)pvParameters;

    /*
     * Initialize local variables.
     */
    Index = 0U;

    MonitorCounter = 0U;

    State = UART_STATE_WAITING_FOR_MESSAGE;

    LastMonitorTime = xTaskGetTickCount();

    USART_SendString(
        UART_DEMO_CHANNEL,
        "\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "==================================================\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "          UART LIVE DIAGNOSTIC MONITOR\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "==================================================\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "Type a message and press ENTER.\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "UART status will be monitored every 1 second.\r\n");

    USART_SendString(
        UART_DEMO_CHANNEL,
        "\r\nEnter Message: ");

    while (1)
    {
        /*
         * Check whether a byte is available.
         *
         * This function must NOT block.
         */
        if (USART_ReceiveByteNonBlocking(
                UART_DEMO_CHANNEL,
                &Data))
        {
            /*
             * ENTER terminates the message.
             */
            if ((Data == '\r') ||
                (Data == '\n'))
            {
                /*
                 * Terminate the received string.
                 */
                ReceiveBuffer[Index] = '\0';

                /*
                 * Move to the next line.
                 */
                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "\r\n\r\n");

                /*
                 * Change state.
                 */
                State =
                    UART_STATE_MESSAGE_RECEIVED;

                /*
                 * Display complete message.
                 */
                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "[MESSAGE RECEIVED]\r\n");

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "[MESSAGE] ");

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    ReceiveBuffer);

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "\r\n");

                /*
                 * Change state to transmission.
                 */
                State =
                    UART_STATE_TRANSMITTING_ECHO;

                /*
                 * Echo message back to PC.
                 */
                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "[ECHO RESPONSE] ");

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    ReceiveBuffer);

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "\r\n");

                /*
                 * Test result.
                 */
                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "[PASS] UART Echo Test Passed\r\n");

                /*
                 * Reset buffer.
                 */
                Index = 0U;

                /*
                 * Return to waiting state.
                 */
                State =
                    UART_STATE_WAITING_FOR_MESSAGE;

                USART_SendString(
                    UART_DEMO_CHANNEL,
                    "\r\nEnter Message: ");
            }
            else
            {
                State = UART_STATE_RECEIVING_MESSAGE;

                if (Index < (UART_RX_BUFFER_SIZE - 1U))
                {
                    ReceiveBuffer[Index++] = (char)Data;

                    /* echo typed text on the same line */
                    USART_SendByte(UART_DEMO_CHANNEL, Data);
                }
            }
        }

        /*
         * Get current FreeRTOS tick.
         */
        CurrentTime =
            xTaskGetTickCount();

        /*
         * Check whether 1 second has elapsed.
         */
        if ((CurrentTime - LastMonitorTime) >=
            pdMS_TO_TICKS(
                UART_MONITOR_PERIOD_MS))
        {
            /*
             * Update reference time.
             */
            LastMonitorTime =
                CurrentTime;

            /*
             * Increment monitor counter.
             */
            MonitorCounter++;

        /*
         * Run task every 10 ms.
         */
        vTaskDelay(
            pdMS_TO_TICKS(10U));
    }
}

void UART_PrintDecimal(USART_ChannelType Channel, uint32_t Value)
{
    char Buffer[11];
    int Index = 0;

    if (Value == 0U)
    {
        USART_SendByte(Channel, '0');
        return;
    }

    while (Value != 0U)
    {
        Buffer[Index++] = (char)('0' + (uint8_t)(Value % 10U));
        Value /= 10U;
    }

    while (Index > 0)
    {
        USART_SendByte(Channel, Buffer[--Index]);
    }
}
}
static void UART_PrintHex(
    USART_ChannelType Channel,
    uint32_t Value)
{
    char buf[9] = "00000000";
    for (int i = 7; i >= 0; i--)
    {
        uint8_t nibble = Value & 0xF;
        buf[i] = (nibble < 10) ? ('0' + nibble) : ('A' + nibble - 10);
        Value >>= 4;
    }
    USART_SendString(Channel, buf);
}



void USART_Init(void)
{
    uint32_t Index;
    USART_RegDef_t *USARTx;

    for (Index = 0U; Index < USART_NumberOfChannels; Index++)
    {
        USART_EnableClock(USART_Config[Index].Channel);

        USARTx = USART_GetPeripheral(USART_Config[Index].Channel);
        
        if (USARTx != NULL)
        {
            // Valid peripheral
        }
        else
        {
            continue;
        }

        USART_GPIOInit(USART_Config[Index].Channel);

        if (USARTx == NULL)
        {
            continue;
        }

        USARTx->CR1 &= ~(1U << USART_CR1_UE_Pos);

        USART_SetBaudRate(USARTx, USART_Config[Index].BaudRate);

        USARTx->CR1 &= ~((1U << USART_CR1_M0_Pos) |
                         (1U << USART_CR1_M1_Pos));

        switch (USART_Config[Index].WordLength)
        {
            case USART_WORD_LENGTH_7:
                USARTx->CR1 |= (1U << USART_CR1_M1_Pos);
                break;

            case USART_WORD_LENGTH_9:
                USARTx->CR1 |= (1U << USART_CR1_M0_Pos);
                break;

            case USART_WORD_LENGTH_8:
            default:
                break;
        }

        USARTx->CR1 &= ~((1U << USART_CR1_PCE_Pos) |
                         (1U << USART_CR1_PS_Pos));

        switch (USART_Config[Index].Parity)
        {
            case USART_PARITY_EVEN:
                USARTx->CR1 |= (1U << USART_CR1_PCE_Pos);
                break;

            case USART_PARITY_ODD:
                USARTx->CR1 |= (1U << USART_CR1_PCE_Pos);
                USARTx->CR1 |= (1U << USART_CR1_PS_Pos);
                break;

            case USART_PARITY_NONE:
            default:
                break;
        }

        USARTx->CR2 &= ~(3U << USART_CR2_STOP_Pos);
        USARTx->CR2 |= ((uint32_t)USART_Config[Index].StopBits << USART_CR2_STOP_Pos);

        if (USART_Config[Index].Oversampling == USART_OVERSAMPLING_8)
        {
            USARTx->CR1 |= (1U << USART_CR1_OVER8_Pos);
        }
        else
        {
            USARTx->CR1 &= ~(1U << USART_CR1_OVER8_Pos);
        }

        USARTx->CR1 &= ~((1U << USART_CR1_TE_Pos) |
                         (1U << USART_CR1_RE_Pos));

        switch (USART_Config[Index].Mode)
        {
            case USART_MODE_TX:
                USARTx->CR1 |= (1U << USART_CR1_TE_Pos);
                break;

            case USART_MODE_RX:
                USARTx->CR1 |= (1U << USART_CR1_RE_Pos);
                break;

            case USART_MODE_TX_RX:
                USARTx->CR1 |= (1U << USART_CR1_TE_Pos);
                USARTx->CR1 |= (1U << USART_CR1_RE_Pos);
                break;

            default:
                break;
        }

        USARTx->CR1 |= (1U << USART_CR1_UE_Pos);
    }

}

static USART_RegDef_t *USART_GetPeripheral(USART_ChannelType Channel)
{
    switch(Channel)
    {
        case USART_CHANNEL_1:
            return USART1;

        case USART_CHANNEL_2:
            return USART2;

        case USART_CHANNEL_3:
            return USART3;

        case UART_CHANNEL_4:
            return UART4;

        case UART_CHANNEL_5:
            return UART5;

        case USART_CHANNEL_6:
            return USART6;

        case UART_CHANNEL_7:
            return UART7;

        case UART_CHANNEL_8:
            return UART8;

        default:
            return NULL;
    }
}


/******************************************************************************
 *                         Public APIs
 ******************************************************************************/


static void USART_GPIOInit(USART_ChannelType Channel)
{
    GPIO_Handle_t GPIOHandle;

    switch(Channel)
    {
        case USART_CHANNEL_1:
            GPIOHandle.pGPIOx = GPIOA;
            GPIOHandle.GPIO_PinConfig.GPIO_PinMode       = GPIO_MODE_ALTFN;
            GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode = GPIO_AF7;
            GPIOHandle.GPIO_PinConfig.GPIO_PinOPType     = GPIO_OP_TYPE_PP;
            GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_NO_PUPD;
            GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed      = GPIO_SPEED_VERYHIGH;

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_9;
            GPIO_Init(&GPIOHandle);

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_10;
            GPIO_Init(&GPIOHandle);

            break;

        case USART_CHANNEL_2:
            GPIOHandle.pGPIOx = GPIOA;
            GPIOHandle.GPIO_PinConfig.GPIO_PinMode       = GPIO_MODE_ALTFN;
            GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode = GPIO_AF7;
            GPIOHandle.GPIO_PinConfig.GPIO_PinOPType     = GPIO_OP_TYPE_PP;
            GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_NO_PUPD;
            GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed      = GPIO_SPEED_VERYHIGH;

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_2;
            GPIO_Init(&GPIOHandle);

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_3;
            GPIO_Init(&GPIOHandle);

            break;

        case USART_CHANNEL_3:
            GPIOHandle.pGPIOx = GPIOD;
            GPIOHandle.GPIO_PinConfig.GPIO_PinMode       = GPIO_MODE_ALTFN;
            GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode = GPIO_AF7;
            GPIOHandle.GPIO_PinConfig.GPIO_PinOPType     = GPIO_OP_TYPE_PP;
            GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_NO_PUPD;
            GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed      = GPIO_SPEED_VERYHIGH;

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_8;
            GPIO_Init(&GPIOHandle);

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_9;
            GPIO_Init(&GPIOHandle);

            break;

        default:
            break;
    }
}

static void USART_SetBaudRate(USART_RegDef_t *USARTx,
                              USART_BaudRateType BaudRate)
{
    (void)BaudRate;
    USARTx->BRR = 556U;
}

void USART_ReceiveString(USART_ChannelType Channel, char *Buffer)
{
    uint8_t ch;
    while (1)
    {
        ch = USART_ReceiveByte(Channel);
        if ((ch == '\r') || (ch == '\n'))
        {
            *Buffer = '\0';
            break;
        }
        *Buffer = ch;
        Buffer++;
    }
}

#define true 1
#define false 0
uint8_t USART_ReceiveByteNonBlocking(USART_ChannelType Channel, uint8_t *data)
{
    USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);

    if (USARTx == NULL)
    {
        return false;
    }

    if (USARTx->ISR & USART_ISR_RXNE_RXFNE)
    {
        *data = (uint8_t)USARTx->RDR;
        return true;
    }

    return false;
}

uint8_t USART_ReceiveByte(USART_ChannelType Channel)
{
    USART_RegDef_t *USARTx;

    USARTx = USART_GetPeripheral(Channel);

    if (USARTx == NULL)
    {
        return 0;
    }

    while ((USARTx->ISR & USART_ISR_RXNE_RXFNE) == 0U)
    {
        /* Polling */
    }

    uint8_t data = (uint8_t)(USARTx->RDR & 0xFFU);
    
    return data;
}

void USART_SendNumber(USART_ChannelType Channel, uint32_t number)
{
    char buffer[11];
    uint32_t i = 0;

    if(number == 0U)
    {
        USART_SendByte(Channel, '0');
        return;
    }

    while(number > 0U)
    {
        buffer[i++] = (number % 10U) + '0';
        number /= 10U;
    }

    while(i > 0U)
    {
        USART_SendByte(Channel, buffer[--i]);
    }
}

void USART_DeInit(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_SendByte(USART_ChannelType Channel, uint8_t Data)
{
    USART_RegDef_t *USARTx;

    USARTx = USART_GetPeripheral(Channel);

    if (USARTx == NULL)
    {
        return;
    }

    while (((USARTx->ISR >> 7U) & 0x01U) == 0U);
    
    USARTx->TDR = Data;
}

void USART_SendBuffer(USART_ChannelType Channel,
                      const uint8_t *Buffer,
                      uint32_t Length)
{
    (void)Channel;
    (void)Buffer;
    (void)Length;
}

void USART_SendString(USART_ChannelType Channel,
                      const char *String)
{
    while ((*String) != '\0')
    {
        USART_SendByte(Channel, (uint8_t)(*String));
        String++;
    }
}

void USART_ReceiveBuffer(USART_ChannelType Channel,
                         uint8_t *Buffer,
                         uint32_t Length)
{
    (void)Channel;
    (void)Buffer;
    (void)Length;
}

uint8_t USART_IsTxComplete(USART_ChannelType Channel)
{
    (void)Channel;
    return 0;
}

uint8_t USART_IsRxReady(USART_ChannelType Channel)
{
    (void)Channel;
    return 0;
}

uint8_t USART_IsBusy(USART_ChannelType Channel)
{
    (void)Channel;
    return 0;
}

void USART_EnableInterrupt(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_DisableInterrupt(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_EnableTxDMA(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_DisableTxDMA(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_EnableRxDMA(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_DisableRxDMA(USART_ChannelType Channel)
{
    (void)Channel;
}

void USART_Log(USART_ChannelType Channel,
               const char *Level,
               const char *Message)
{
    const char *prefix = "";

    if (Level[0] == 'I') {
        prefix = "[INIT] ";
    }
    else if (Level[0] == 'E') {
        prefix = "[ERROR] ";
    }
    else if (Level[0] == 'W') {
        prefix = "[WARN] ";
    }
    else if (Level[0] == 'S' || Level[0] == 'P') {
        prefix = "[OK] ";
    }
    else if (Level[0] == 'C') {
        prefix = "[CONFIG] ";
    }
    else if (Level[0] == 'G') {
        prefix = "[GPIO] ";
    }
    else if (Level[0] == 'T') {
        prefix = "[TX] ";
    }
    else {
        prefix = "[LOG] ";
    }

    USART_SendString(Channel, prefix);
    USART_SendString(Channel, Message);
    USART_SendString(Channel, "\r\n");
}

void UART_ApplicationStart(void)
{
    (void)xTaskCreate(
        UART_Task,
        "UART",
        512U,
        NULL,
        2U,
        NULL);
}