/******************************************************************************
 * @file    uart.h
 * @brief   UART/USART Driver Header File
 * @author  Manoj Kumar
 * @version 2.1
 * @date    2026-07-22
 *
 * @details
 * This header file provides the public API for the STM32H7 UART/USART driver.
 * It supports polling-based communication with comprehensive logging capabilities.
 *
 * Features:
 * - Polling-based TX/RX operations
 * - Comprehensive logging with colored output
 * - Support for all 8 UART/USART channels
 * - Baud rate: 115200 bps (configurable)
 * - Word length: 8 bits
 * - No parity
 * - 1 stop bit
 *
 * @note Header file loaded successfully
 *
 ******************************************************************************/

#ifndef UART_H_
#define UART_H_

/******************************************************************************
 *                              Header Files
 *****************************************************************************/

#include <stdint.h>
#include <stddef.h>
#include "uart_types.h"
#include "uart_cfg.h"
#include "stdbool.h"

/******************************************************************************
 *                              Defines
 *****************************************************************************/

/**
 * @brief ISR Register Bit Definitions
 */
#define USART_ISR_RXNE_RXFNE      (1U << 5)    /* RX Data Not Empty Flag */
#define USART_ISR_TXE_TXFNF       (1U << 7)    /* TX Data Register Empty Flag */
#define USART_ISR_TC              (1U << 6)    /* Transmission Complete Flag */

/**
 * @brief CR1 Register Bit Positions
 */
#define USART_CR1_UE_Pos           0U           /* USART Enable */
#define USART_CR1_RE_Pos           2U           /* Receiver Enable */
#define USART_CR1_TE_Pos           3U           /* Transmitter Enable */
#define USART_CR1_RXNEIE_Pos       5U           /* RX Not Empty Interrupt Enable */
#define USART_CR1_TCIE_Pos         6U           /* TX Complete Interrupt Enable */
#define USART_CR1_TXE_TXFNF_IE_Pos 7U           /* TX Register Empty Interrupt Enable */
#define USART_CR1_PS_Pos           9U           /* Parity Selection */
#define USART_CR1_PCE_Pos          10U          /* Parity Control Enable */
#define USART_CR1_M0_Pos           12U          /* Word Length Bit 0 */
#define USART_CR1_M1_Pos           28U          /* Word Length Bit 1 */
#define USART_CR1_OVER8_Pos        15U          /* Oversampling Mode */

/**
 * @brief CR2 Register Bit Positions
 */
#define USART_CR2_STOP_Pos         12U          /* Stop Bits */

/******************************************************************************
 *                         Initialization APIs
 *****************************************************************************/

/**
 * @brief Initialize all UART/USART channels
 *
 * @details
 * Initializes all configured UART/USART channels with the following sequence:
 * 1. Enable peripheral clock
 * 2. Configure GPIO pins (TX/RX)
 * 3. Configure USART registers (baud rate, frame format, mode)
 * 4. Enable USART
 *
 * @return None
 *
 * @note This function must be called before any TX/RX operations
 * @note Logging is enabled for all initialization steps
 */
void USART_Init(void);

/**
 * @brief De-initialize a UART/USART channel
 *
 * @param[in] Channel USART Channel to de-initialize
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_DeInit(USART_ChannelType Channel);

/**
 * @brief Send a 32-bit number as decimal ASCII string
 *
 * @param[in] Channel USART Channel
 * @param[in] number  32-bit unsigned integer to send
 *
 * @return None
 *
 * @example
 * USART_SendNumber(USART_CHANNEL_3, 12345);
 * // Output: "12345"
 */
void USART_SendNumber(USART_ChannelType Channel, uint32_t number);

/******************************************************************************
 *                         Transmission APIs
 *****************************************************************************/

/**
 * @brief Send a single byte using polling
 *
 * @param[in] Channel USART Channel
 * @param[in] Data    Byte to send (0-255)
 *
 * @return None
 *
 * @details
 * This function waits for the TXE (TX Data Register Empty) flag and then
 * writes the byte to the TDR (Transmit Data Register).
 * Blocking operation - waits until the byte is sent.
 *
 * @note Uses polling (blocking)
 * @note Comprehensive logging on each step
 */
void USART_SendByte(USART_ChannelType Channel, uint8_t Data);

/**
 * @brief Send a buffer of bytes
 *
 * @param[in] Channel USART Channel
 * @param[in] Buffer  Pointer to data buffer
 * @param[in] Length  Number of bytes to send
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_SendBuffer(USART_ChannelType Channel,
                      const uint8_t *Buffer,
                      uint32_t Length);

/**
 * @brief Send a null-terminated string
 *
 * @param[in] Channel USART Channel
 * @param[in] String  Pointer to null-terminated string
 *
 * @return None
 *
 * @details
 * Sends each character of the string until '\0' is encountered.
 * Uses USART_SendByte() internally.
 *
 * @example
 * USART_SendString(USART_CHANNEL_3, "Hello World\r\n");
 */
void USART_SendString(USART_ChannelType Channel,
                      const char *String);

/**
 * @brief Send a formatted log message with color-coded level
 *
 * @param[in] Channel  USART Channel
 * @param[in] Level    Log level ('I', 'E', 'W', 'S', 'P', 'C', 'G')
 * @param[in] Message  Log message string
 *
 * @return None
 *
 * @details
 * Log levels:
 * - 'I' (INFO)    : Cyan  - Information messages
 * - 'E' (ERROR)   : Red   - Error messages
 * - 'W' (WARNING) : Yellow- Warning messages
 * - 'S' (SUCCESS) : Green - Success/OK messages
 * - 'P' (PASS)    : Green - Test passed messages
 * - 'C' (CONFIG)  : Magenta- Configuration messages
 * - 'G' (GPIO)    : Blue  - GPIO configuration messages
 * - 'T' (TX/RX)   : White - Transmission/Reception messages
 *
 * @example
 * USART_Log(USART_CHANNEL_3, "I", "Initializing UART");
 * USART_Log(USART_CHANNEL_3, "S", "Initialization Complete");
 * USART_Log(USART_CHANNEL_3, "E", "Error occurred");
 *
 * @note Automatically adds '\r\n' at the end
 * @note Uses ANSI color codes for colored output
 */
void USART_Log(USART_ChannelType Channel,
               const char *Level,
               const char *Message);

/******************************************************************************
 *                         Reception APIs
 *****************************************************************************/

/**
 * @brief Receive a single byte using polling
 *
 * @param[in] Channel USART Channel
 *
 * @return Received byte (0-255)
 *
 * @details
 * This function waits for the RXNE (RX Data Not Empty) flag and then
 * reads the byte from the RDR (Receive Data Register).
 * Blocking operation - waits until data is available.
 *
 * @note Uses polling (blocking)
 * @note Comprehensive logging on each step
 */
uint8_t USART_ReceiveByte(USART_ChannelType Channel);

/**
 * @brief Receive a single byte using non-blocking polling
 *
 * @param[in]  Channel USART Channel
 * @param[out] data    Pointer to store received byte
 *
 * @return true if data available, false otherwise
 *
 * @details
 * Non-blocking version. Returns immediately.
 * If RXNE flag is set, reads the byte and returns true.
 * Otherwise returns false without waiting.
 *
 * @note Non-blocking (returns immediately)
 * @note Check return value to determine if data was received
 */
uint8_t USART_ReceiveByteNonBlocking(USART_ChannelType Channel, uint8_t *data);

/**
 * @brief Receive a string using polling
 *
 * @param[in]  Channel USART Channel
 * @param[out] Buffer  Pointer to character buffer for received string
 *
 * @return None
 *
 * @details
 * Receives characters until '\r' or '\n' (Enter key) is pressed.
 * Null-terminates the string after Enter is detected.
 * Blocking operation - waits for each character.
 *
 * @note Buffer must be large enough to hold the string
 * @note Reception stops on Enter key (\r or \n)
 * @note Uses polling (blocking)
 * @note Comprehensive logging on each step
 *
 * @example
 * char buffer[64];
 * USART_ReceiveString(USART_CHANNEL_3, buffer);
 * // User types "Hello" and presses ENTER
 * // buffer now contains "Hello\0"
 */
void USART_ReceiveString(USART_ChannelType Channel, char *Buffer);

/**
 * @brief Receive a buffer of bytes
 *
 * @param[in]  Channel USART Channel
 * @param[out] Buffer  Pointer to data buffer
 * @param[in]  Length  Number of bytes to receive
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_ReceiveBuffer(USART_ChannelType Channel,
                         uint8_t *Buffer,
                         uint32_t Length);

/******************************************************************************
 *                         Status APIs
 *****************************************************************************/

/**
 * @brief Check if transmission is complete
 *
 * @param[in] Channel USART Channel
 *
 * @return true if TC (Transmission Complete) flag is set, false otherwise
 *
 * @note Not implemented yet
 */
uint8_t USART_IsTxComplete(USART_ChannelType Channel);

/**
 * @brief Check if RX data is ready
 *
 * @param[in] Channel USART Channel
 *
 * @return true if RXNE (RX Data Not Empty) flag is set, false otherwise
 *
 * @note Not implemented yet
 */
uint8_t USART_IsRxReady(USART_ChannelType Channel);

/**
 * @brief Check if UART is busy (TX or RX in progress)
 *
 * @param[in] Channel USART Channel
 *
 * @return true if UART is busy, false otherwise
 *
 * @note Not implemented yet
 */
uint8_t USART_IsBusy(USART_ChannelType Channel);

/******************************************************************************
 *                         Interrupt APIs
 *****************************************************************************/

/**
 * @brief Enable UART interrupts
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @details
 * Enables the following interrupts:
 * - RX Not Empty (RXNEIE)
 * - TX Data Register Empty (TXEIE)
 * - Transmission Complete (TCIE)
 *
 * @note Not implemented yet
 * @note Requires interrupt handler implementation
 */
void USART_EnableInterrupt(USART_ChannelType Channel);

/**
 * @brief Disable UART interrupts
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_DisableInterrupt(USART_ChannelType Channel);

/******************************************************************************
 *                         DMA APIs
 *****************************************************************************/

/**
 * @brief Enable TX DMA
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @note Not implemented yet
 * @note Requires DMA controller configuration
 */
void USART_EnableTxDMA(USART_ChannelType Channel);

/**
 * @brief Disable TX DMA
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_DisableTxDMA(USART_ChannelType Channel);

/**
 * @brief Enable RX DMA
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @note Not implemented yet
 * @note Requires DMA controller configuration
 */
void USART_EnableRxDMA(USART_ChannelType Channel);

/**
 * @brief Disable RX DMA
 *
 * @param[in] Channel USART Channel
 *
 * @return None
 *
 * @note Not implemented yet
 */
void USART_DisableRxDMA(USART_ChannelType Channel);

void UART_ApplicationStart(void);

#endif /* UART_H_ */
