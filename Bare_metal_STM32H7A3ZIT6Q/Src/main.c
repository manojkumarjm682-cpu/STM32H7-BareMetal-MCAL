/**
 * @file main.c
 * @brief STM32H7 UART Driver Release 2.1 - Main Application
 * @author Manoj Kumar
 */

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "stm32h7xx_gpio.h"
#include "stm32h7xx_rcc.h"
#include "uart.h"

#include "spi.h"

/* Task Handles */
static TaskHandle_t UART_TaskHandle;
static TaskHandle_t UART_Task2Handle;
static void UART_TASK_CHECK_RUNNING1(
    USART_ChannelType Channel);
static void UART_SendHex32(
    USART_ChannelType Channel,
    uint32_t Data);
/* UART Task 1 */
static void UART_TASK_CHECK_RUNNING(USART_ChannelType Channel)
{
    USART_SendString(Channel, "UART Task Running\r\n");
}

static void UART_Task(void *argument)
{
    (void)argument;

    while (1)
    {
        UART_TASK_CHECK_RUNNING(2);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}




static void UART_Task2(void *argument)
{
    (void)argument;

    while (1)
    {
        UART_TASK_CHECK_RUNNING1(2);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void UART_SendHex8(USART_ChannelType Channel, uint8_t Data)
{
    static const char hex[] = "0123456789ABCDEF";
    char buf[5];

    buf[0] = '0';
    buf[1] = 'x';
    buf[2] = hex[(Data >> 4U) & 0x0FU];
    buf[3] = hex[Data & 0x0FU];
    buf[4] = '\0';

    USART_SendString(Channel, buf);
}

static void UART_SendHex32(USART_ChannelType Channel, uint32_t Data)
{
    static const char hex[] = "0123456789ABCDEF";
    char buf[11];

    buf[0] = '0';
    buf[1] = 'x';

    buf[2] = hex[(Data >> 28U) & 0x0FU];
    buf[3] = hex[(Data >> 24U) & 0x0FU];
    buf[4] = hex[(Data >> 20U) & 0x0FU];
    buf[5] = hex[(Data >> 16U) & 0x0FU];
    buf[6] = hex[(Data >> 12U) & 0x0FU];
    buf[7] = hex[(Data >> 8U) & 0x0FU];
    buf[8] = hex[(Data >> 4U) & 0x0FU];
    buf[9] = hex[Data & 0x0FU];
    buf[10] = '\0';

    USART_SendString(Channel, buf);
}
static void SPI_DebugTask(void *argument)
{
    (void)argument;
    while (1)
    {
        /*
         * Debug:
         * TxData = 0x55
         * RxData = 0x55
         */

        uint8_t RxData = 0U;
        SPI_StatusType Status;

        for (uint8_t TxData = 1U; TxData <= 20U; TxData++)
        {
            uint8_t RxData = 0U;
            SPI_StatusType Status;

            Status = SPI_TransmitReceive(
                         SPI_CHANNEL_1,
                         TxData,
                         &RxData
                     );

            USART_SendString(2, "SPI Tx = ");
            UART_SendHex8(2, TxData);

            USART_SendString(2, ", Rx = ");
            UART_SendHex8(2, RxData);
            USART_SendString(2, "\r\n");

            if (Status == E_OK)
            {
                USART_SendString(2, "SPI Transfer: SUCCESS\r\n");
            }
            else
            {
                USART_SendString(2, "SPI Transfer: FAILED\r\n");
            }
        }


        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    /* Enable GPIO clocks */
    GPIOA_PCLK_EN();
    GPIOB_PCLK_EN();
    GPIOC_PCLK_EN();
    GPIOD_PCLK_EN();

    /* Enable SYSCFG clock */
    SYSCFG_PCLK_EN();

    /* Initialize USART */
    USART_Init();

    /* Initialize SPI */
    SPI_init();

    /* Create SPI debug task */
    if (xTaskCreate(SPI_DebugTask,
                    "SPI_DBG",
                    512,
                    NULL,
                    3,
                    NULL) != pdPASS)
    {
        while (1)
        {
        }
    }

    /* Create UART Task */
    if (xTaskCreate(UART_Task,
                    "UART",
                    512,
                    NULL,
                    1,
                    &UART_TaskHandle) != pdPASS)
    {
        while (1)
        {
        }
    }

    /* Create UART Task 2 */
    if (xTaskCreate(UART_Task2,
                    "UART2",
                    512,
                    NULL,
                    2,
                    &UART_Task2Handle) != pdPASS)
    {
        while (1)
        {
        }
    }

    /* Start FreeRTOS Scheduler */
    vTaskStartScheduler();

    return 0;
}

static void UART_SendBitStatus(
    USART_ChannelType Channel,
    const char *Name,
    uint32_t RegisterValue,
    uint32_t Bit)
{
    USART_SendString(Channel, Name);
    USART_SendString(Channel,
                     (RegisterValue & (1UL << Bit)) ? "SET\r\n" : "CLEAR\r\n");
}

static void UART_SendFieldHex(
    USART_ChannelType Channel,
    const char *Name,
    uint32_t Value)
{
    USART_SendString(Channel, Name);
    UART_SendHex32(Channel, Value);
    USART_SendString(Channel, "\r\n");
}

static void UART_SendMbr(USART_ChannelType Channel, uint32_t Mbr)
{
    static const char *const Prescaler[] =
    {
        " /2\r\n", "/4\r\n", "/8\r\n", "/16\r\n",
        "/32\r\n", "/64\r\n", "/128\r\n", "/256\r\n"
    };

    USART_SendString(Channel, "SPI baud prescaler =");
    USART_SendString(Channel, Prescaler[Mbr & 0x07U]);
}

/* UART Task 2 */
static void UART_TASK_CHECK_RUNNING1(USART_ChannelType Channel)
{
    SPI_RegisterSnapshotType Snapshot;
    uint32_t dsize;
    uint32_t fthlv;

    USART_SendString(Channel, "UART TASK 2 MANOJKUMAR J M\r\n");

    if (SPI_GetRegisterSnapshot(SPI_CHANNEL_1, &Snapshot) != E_OK)
    {
        USART_SendString(Channel, "SPI register snapshot: FAILED\r\n");
        return;
    }

    /* Raw register values */
  /*  USART_SendString(Channel, "SPI CR1 = ");
    UART_SendHex32(Channel, Snapshot.CR1);
    USART_SendString(Channel, "\r\nSPI CR2 = ");
    UART_SendHex32(Channel, Snapshot.CR2);
    USART_SendString(Channel, "\r\nSPI CFG1 = ");
    UART_SendHex32(Channel, Snapshot.CFG1);
    USART_SendString(Channel, "\r\nSPI CFG2 = ");
    UART_SendHex32(Channel, Snapshot.CFG2);
    USART_SendString(Channel, "\r\nSPI SR = ");
    UART_SendHex32(Channel, Snapshot.SR);
    USART_SendString(Channel, "\r\n\r\nDecoded SPI status:\r\n");

   UART_SendBitStatus(Channel, "  SPE (SPI enabled): ",
                       Snapshot.CR1, 0U);
    UART_SendBitStatus(Channel, "  CSTART (transfer started): ",
                       Snapshot.CR1, 9U);

   UART_SendFieldHex(Channel, "  TSIZE (transfer frames): ",
                      Snapshot.CR2 & 0xFFFFU);
    
    dsize = (Snapshot.CFG1 & 0x1FU) + 1U;
    fthlv = ((Snapshot.CFG1 >> 5U) & 0x0FU) + 1U;

    UART_SendFieldHex(Channel, "  DSIZE (data bits): ", dsize);
    UART_SendFieldHex(Channel, "  FTHLV (FIFO threshold frames): ", fthlv);
    UART_SendMbr(Channel, (Snapshot.CFG1 >> 28U) & 0x07U);

  
    UART_SendBitStatus(Channel, "  MASTER mode: ",
                       Snapshot.CFG2, 22U);
    UART_SendBitStatus(Channel, "  CPHA (clock phase): ",
                       Snapshot.CFG2, 24U);
    UART_SendBitStatus(Channel, "  CPOL (clock polarity): ",
                       Snapshot.CFG2, 25U);
    UART_SendBitStatus(Channel, "  SSM (software SS management): ",
                       Snapshot.CFG2, 26U);

    
    UART_SendBitStatus(Channel, "  RXP (receive data available): ",
                       Snapshot.SR, 0U);
    UART_SendBitStatus(Channel, "  TXP (transmit space available): ",
                       Snapshot.SR, 1U);
    UART_SendBitStatus(Channel, "  DXP (duplex data available): ",
                       Snapshot.SR, 2U);
    UART_SendBitStatus(Channel, "  EOT (transfer complete): ",
                       Snapshot.SR, 3U);
    UART_SendBitStatus(Channel, "  UDR (underrun error): ",
                       Snapshot.SR, 5U);
    UART_SendBitStatus(Channel, "  OVR (overrun error): ",
                       Snapshot.SR, 6U);
    UART_SendBitStatus(Channel, "  CRC error: ",
                       Snapshot.SR, 7U);
    UART_SendBitStatus(Channel, "  MODF (mode fault): ",
                       Snapshot.SR, 9U);
*/
    USART_SendString(Channel, "\r\n");
}
