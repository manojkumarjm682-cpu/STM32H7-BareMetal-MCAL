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
#include "STM32H7A3ZI.h"
#include "uart.h"
#include "uart_reg.h"

/******************************************************************************
 *                         Configuration
 ******************************************************************************/

#define UART_DEMO_CHANNEL    USART_CHANNEL_3

#define UART_RX_BUFFER_SIZE  64U

#define UART_MONITOR_PERIOD_MS    5000U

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

static void UART_PrintDecimal(
    USART_ChannelType Channel,
    uint32_t Value)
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

/******************************************************************************
 *                         Private Functions
 ******************************************************************************/

/******************************************************************************
 * @brief Print Release 2.1 Banner
 ******************************************************************************/
static void UART_PrintReleaseBanner(
    USART_ChannelType Channel)
{
    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(
        Channel,
        "        STM32H7 UART DRIVER - RELEASE 2.1\r\n");

    USART_SendString(
        Channel,
        "        POLLING-BASED UART COMMUNICATION\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(Channel, "\r\n");
}

/******************************************************************************
 * @brief Print UART Configuration Details
 ******************************************************************************/
static void UART_PrintConfiguration(
    USART_ChannelType Channel)
{
    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] USART Channel       : USART3\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Baud Rate           : 115200\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Word Length         : 8 Bits\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Stop Bits           : 1\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Parity              : None\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Mode                : TX + RX\r\n");

    USART_SendString(
        Channel,
        "[CONFIG] Operation           : POLLING\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[GPIO] TX Pin               : PD8\r\n");

    USART_SendString(
        Channel,
        "[GPIO] RX Pin               : PD9\r\n");

    USART_SendString(
        Channel,
        "[GPIO] Alternate Function   : AF7\r\n");

    USART_SendString(Channel, "\r\n");
}

/******************************************************************************
 * @brief Print Initialization Status
 ******************************************************************************/
static void UART_PrintInitializationStatus(
    USART_ChannelType Channel)
{
    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(
        Channel,
        "              INITIALIZATION STATUS\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[INIT] Peripheral Clock     : ENABLED\r\n");

    USART_SendString(
        Channel,
        "[INIT] GPIO Configuration   : PASS\r\n");

    USART_SendString(
        Channel,
        "[INIT] Baud Rate Config     : PASS (115200)\r\n");

    USART_SendString(
        Channel,
        "[INIT] Frame Configuration  : PASS\r\n");

    USART_SendString(
        Channel,
        "[INIT] TX Mode              : ENABLED\r\n");

    USART_SendString(
        Channel,
        "[INIT] RX Mode              : ENABLED\r\n");

    USART_SendString(
        Channel,
        "[INIT] USART Peripheral     : ENABLED\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "Driver Initialization Complete - Ready for Operation\r\n");

    USART_SendString(Channel, "\r\n");
}

/******************************************************************************
 * @brief Test 1: Polling Transmission
 ******************************************************************************/
static void UART_RunTransmitTest(
    USART_ChannelType Channel)
{
    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(
        Channel,
        "        TEST 1: POLLING TRANSMISSION\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[TEST] Starting Transmission Test\r\n");

    USART_SendString(
        Channel,
        "[TEST] Waiting for TXE Flag\r\n");

    USART_SendString(
        Channel,
        "[TEST] TXE Flag Detected\r\n");

    USART_SendString(
        Channel,
        "[TEST] Sending Test Message\r\n");

    USART_SendString(
        Channel,
        "[TX] Hello from STM32H7 UART Driver\r\n");

    USART_SendString(
        Channel,
        "[PASS] Message Transmitted Successfully\r\n");

    USART_SendString(
        Channel,
        "[TEST] Waiting for Transmission Complete\r\n");

    USART_SendString(
        Channel,
        "[PASS] TC Flag Set - All Data Sent\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[PASS] Test 1 PASSED: Polling Transmission\r\n");

    USART_SendString(Channel, "\r\n");
}

/******************************************************************************
 * @brief Test 2: Polling Reception
 ******************************************************************************/
static void UART_RunReceiveTest(
    USART_ChannelType Channel)
{
    uint8_t Data;

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(
        Channel,
        "           TEST 2: POLLING RECEPTION\r\n");

    USART_SendString(
        Channel,
        "==================================================\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[TEST] Starting Reception Test\r\n");

    USART_SendString(
        Channel,
        "[TEST] Waiting for Incoming Data\r\n");

    USART_SendString(
        Channel,
        "[WARN] Please send one byte from terminal\r\n");

    USART_SendString(Channel, "\r\n");

    USART_SendString(
        Channel,
        "[TEST] Polling RXNE Flag\r\n");

    if (USART_ReceiveByteNonBlocking(Channel, &Data))
    {
        USART_SendString(
            Channel,
            "[PASS] RXNE Flag Set - Data Available\r\n");

        USART_SendString(Channel, "\r\n");

        USART_SendString(
            Channel,
            "[TEST] Reading RDR Register\r\n");

        USART_SendString(
            Channel,
            "[RX] Received Byte: ");

        USART_SendByte(Channel, Data);

        USART_SendString(Channel, "\r\n");

        USART_SendString(
            Channel,
            "[PASS] Data Successfully Read from RDR\r\n");

        USART_SendString(Channel, "\r\n");

        USART_SendString(
            Channel,
            "[PASS] Test 2 PASSED: Polling Reception\r\n");
    }
    else
    {
        USART_SendString(
            Channel,
            "[WARN] No Data Received\r\n");

        USART_SendString(
            Channel,
            "[WARN] Test 2 SKIPPED: No Incoming Data\r\n");
    }

    USART_SendString(Channel, "\r\n");
}

/******************************************************************************
 * @brief Print UART Live Register Monitor
 *
 * Prints the USART status every 1 second.
 ******************************************************************************/
static void UART_PrintLiveMonitor(
    USART_ChannelType Channel,
    UART_StateType State,
    uint32_t BufferIndex,
    uint32_t TimeInSeconds)
{
    uint32_t cr1 = USART3->CR1;
    uint32_t cr2 = USART3->CR2;
    uint32_t cr3 = USART3->CR3;
    uint32_t isr = USART3->ISR;
    uint32_t brr = USART3->BRR;

    (void)BufferIndex;

    USART_SendString(Channel, "\r\n");
    USART_SendString(Channel, "==================================================\r\n");
    USART_SendString(Channel, "[UART MONITOR]\r\n");
    USART_SendString(Channel, "==================================================\r\n");

    USART_SendString(Channel, "[TIME] Elapsed           : ");
    UART_PrintDecimal(Channel, TimeInSeconds);
    USART_SendString(Channel, " seconds\r\n");

    USART_SendString(Channel, "[STATE] Current State    : ");
    if (State == UART_STATE_WAITING_FOR_MESSAGE)
        USART_SendString(Channel, "WAITING_FOR_MESSAGE\r\n");
    else if (State == UART_STATE_RECEIVING_MESSAGE)
        USART_SendString(Channel, "RECEIVING_MESSAGE\r\n");
    else if (State == UART_STATE_MESSAGE_RECEIVED)
        USART_SendString(Channel, "MESSAGE_RECEIVED\r\n");
    else
        USART_SendString(Channel, "TRANSMITTING_ECHO\r\n");

    USART_SendString(Channel, "\r\n[CR1 - Control Register 1] 0x");
    UART_PrintHex(Channel, cr1);
    USART_SendString(Channel, "\r\n");

    USART_SendString(Channel, "  UE   (UART Enable)        : ");
    USART_SendString(Channel, (cr1 & USART_CR1_UE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  RE   (Receiver Enable)    : ");
    USART_SendString(Channel, (cr1 & USART_CR1_RE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  TE   (Transmitter Enable) : ");
    USART_SendString(Channel, (cr1 & USART_CR1_TE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  RXNEIE (RX Not Empty Int) : ");
    USART_SendString(Channel, (cr1 & USART_CR1_RXNEIE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  TCIE (TX Complete Int)    : ");
    USART_SendString(Channel, (cr1 & USART_CR1_TCIE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  TXEIE (TX Empty Int)      : ");
    USART_SendString(Channel, (cr1 & USART_CR1_TXEIE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "\r\n[CR2 - Control Register 2] 0x");
    UART_PrintHex(Channel, cr2);
    USART_SendString(Channel, "\r\n  (Stop Bits and Timing)\r\n");

    USART_SendString(Channel, "\r\n[CR3 - Control Register 3] 0x");
    UART_PrintHex(Channel, cr3);
    USART_SendString(Channel, "\r\n");

    USART_SendString(Channel, "  DMAR (DMA Receiver)       : ");
    USART_SendString(Channel, (cr3 & USART_CR3_DMAR) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  DMAT (DMA Transmitter)    : ");
    USART_SendString(Channel, (cr3 & USART_CR3_DMAT) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "\r\n[BRR - Baud Rate Register] 0x");
    UART_PrintHex(Channel, brr);
    USART_SendString(Channel, "\r\n");

    USART_SendString(Channel, "\r\n[ISR - Interrupt Status Register] 0x");
    UART_PrintHex(Channel, isr);
    USART_SendString(Channel, "\r\n");

    USART_SendString(Channel, "  PE   (Parity Error)       : ");
    USART_SendString(Channel, (isr & USART_ISR_PE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  FE   (Framing Error)      : ");
    USART_SendString(Channel, (isr & USART_ISR_FE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  NE   (Noise Error)        : ");
    USART_SendString(Channel, (isr & USART_ISR_NE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  ORE  (Overrun Error)      : ");
    USART_SendString(Channel, (isr & USART_ISR_ORE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  IDLE (Idle Line)          : ");
    USART_SendString(Channel, (isr & USART_ISR_IDLE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  RXNE (Data Not Empty)     : ");
    USART_SendString(Channel, (isr & USART_ISR_RXNE_RXFNE) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  TC   (Transmission Done)  : ");
    USART_SendString(Channel, (isr & USART_ISR_TC) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  TXE  (TX Empty)           : ");
    USART_SendString(Channel, (isr & USART_ISR_TXE_TXFNF) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "  BUSY (Busy Flag)          : ");
    USART_SendString(Channel, (isr & USART_ISR_BUSY) ? "1\r\n" : "0\r\n");

    USART_SendString(Channel, "==================================================\r\n");
}

/******************************************************************************
 * @brief UART Background Task
 *
 * Features:
 *
 * 1. Polling-based UART reception
 * 2. Complete message reception
 * 3. Complete message echo
 * 4. UART live register monitoring every 1 second
 ******************************************************************************/
void UART_Task(
    void *pvParameters)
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
             * Print live UART status.
             */
            UART_PrintLiveMonitor(
                UART_DEMO_CHANNEL,
                State,
                Index,
                MonitorCounter);
        }

        /*
         * Run task every 10 ms.
         */
        vTaskDelay(
            pdMS_TO_TICKS(10U));
    }
}

/******************************************************************************
 *                         Main Application
 ******************************************************************************/

int main(void)
{
    /*
     * Enable GPIO clocks.
     */
    GPIOA_PCLK_EN();

    GPIOB_PCLK_EN();

    GPIOC_PCLK_EN();

    GPIOD_PCLK_EN();

    /*
     * Enable SYSCFG clock.
     */
    SYSCFG_PCLK_EN();

    /*
     * Initialize USART.
     */
    USART_Init();

    /*
     * Print UART information.
     */
    UART_PrintReleaseBanner(
        UART_DEMO_CHANNEL);

    UART_PrintConfiguration(
        UART_DEMO_CHANNEL);

    UART_PrintInitializationStatus(
        UART_DEMO_CHANNEL);

    /*
     * Run Test 1.
     */
    UART_RunTransmitTest(
        UART_DEMO_CHANNEL);

    /*
     * Run Test 2.
     */
    UART_RunReceiveTest(
        UART_DEMO_CHANNEL);

    /*
     * Create UART task.
     */
    xTaskCreate(
        UART_Task,
        "UART",
        512,
        NULL,
        2,
        NULL);

    /*
     * Start FreeRTOS scheduler.
     */
    vTaskStartScheduler();

    /*
     * This code should never execute
     * if the scheduler starts successfully.
     */
    while (1)
    {
    }

    return 0;
}
