# STM32H7 SPI Driver Development — Complete Flow

**Date:** 20-Sep-2026  
**Target MCU:** STM32H7A3ZIT6Q  
**SPI Master:** STM32H7  
**SPI Slave:** STM32F446RET6  
**Transfer Method:** Polling  
**DMA:** Not used initially  
**Interrupt:** Not used initially  

---

# Table of Contents

1. [SPI Driver Overall Flow](#1-spi-driver-overall-flow)
2. [Hardware Connection](#2-hardware-connection)
3. [SPI Driver Development Stages](#3-spi-driver-development-stages)
4. [SPI Initialization Flow](#4-spi-initialization-flow)
5. [GPIO Configuration](#5-gpio-configuration)
6. [SPI Clock Configuration](#6-spi-clock-configuration)
7. [Get SPI Peripheral Address](#7-get-spi-peripheral-address)
8. [Disable SPI Before Configuration](#8-disable-spi-before-configuration)
9. [Configure SPI_CFG1](#9-configure-spi_cfg1)
10. [Configure SPI_CFG2](#10-configure-spi_cfg2)
11. [Configure SPI_CR2](#11-configure-spi_cr2)
12. [Configure Interrupts](#12-configure-interrupts)
13. [Clear SPI Status Flags](#13-clear-spi-status-flags)
14. [Configure CS GPIO](#14-configure-cs-gpio)
15. [Enable SPI](#15-enable-spi)
16. [Runtime SPI Transfer Flow](#16-runtime-spi-transfer-flow)
17. [Select F4 Slave](#17-select-f4-slave)
18. [Start SPI Transfer](#18-start-spi-transfer)
19. [Wait for TX FIFO Space](#19-wait-for-tx-fifo-space)
20. [Write Data to TXDR](#20-write-data-to-txdr)
21. [Wait for RX Data](#21-wait-for-rx-data)
22. [Read Data from RXDR](#22-read-data-from-rxdr)
23. [Wait for End of Transfer](#23-wait-for-end-of-transfer)
24. [Release F4 Slave](#24-release-f4-slave)
25. [Complete SPI Transaction](#25-complete-spi-transaction)
26. [SPI Driver API Structure](#26-spi-driver-api-structure)
27. [Final Driver Architecture](#27-final-driver-architecture)
28. [Current Development Status](#28-current-development-status)

---

# 1. SPI Driver Overall Flow

The SPI driver has two major parts:

```text
                    SPI DRIVER
                        |
          +-------------+-------------+
          |                           |
          v                           v
    INITIALIZATION              RUNTIME TRANSFER
          |                           |
          v                           v
     SPI_init()              SPI_TransmitReceive()
```

Initialization prepares the peripheral.

Runtime transfer performs the actual SPI communication.

```text
INITIALIZATION

GPIO
  ↓
Clock
  ↓
Peripheral Address
  ↓
SPI Configuration
  ↓
Transfer Configuration
  ↓
CS GPIO
  ↓
SPI Enable
```

```text
RUNTIME TRANSFER

CS LOW
  ↓
CSTART
  ↓
Wait TXP
  ↓
Write TXDR
  ↓
Wait RXP
  ↓
Read RXDR
  ↓
Wait EOT
  ↓
CS HIGH
```

---

# 2. Hardware Connection

Current project:

```text
STM32H7                         STM32F4
MASTER                          SLAVE
------------------------------------------------
SCK     --------------------->  SCK
MOSI    --------------------->  MOSI
MISO    <---------------------  MISO
CS      --------------------->  NSS / CS
GND     ----------------------  GND
```

Therefore:

```text
H7 = SPI Master
F4 = SPI Slave
```

The H7 generates the SPI clock.

The H7 controls the slave-select signal.

```text
H7
 |
 +---- SCK  -----> F4
 |
 +---- MOSI -----> F4
 |
 +---- MISO <----- F4
 |
 +---- CS   -----> F4
 |
 +---- GND  ------ F4
```

---

# 3. SPI Driver Development Stages

The complete development can be divided into:

```text
STAGE 1
Hardware Connection
        ↓
STAGE 2
GPIO Configuration
        ↓
STAGE 3
SPI Clock Enable
        ↓
STAGE 4
SPI Peripheral Address
        ↓
STAGE 5
SPI Register Configuration
        ↓
STAGE 6
SPI Enable
        ↓
STAGE 7
CS Control
        ↓
STAGE 8
Start Transfer
        ↓
STAGE 9
TX/RX Polling
        ↓
STAGE 10
End Of Transfer
        ↓
STAGE 11
CS Release
        ↓
STAGE 12
Communication Test
```

---

# 4. SPI Initialization Flow

`SPI_init()` prepares the SPI peripheral.

```text
1. Configure SPI GPIO
        ↓
2. Enable SPI peripheral clock
        ↓
3. Get SPI peripheral address
        ↓
4. Disable SPI
        ↓
5. Configure SPI_CFG1
        ↓
6. Configure SPI_CFG2
        ↓
7. Configure SPI_CR2
        ↓
8. Configure SPI interrupts
        ↓
9. Clear SPI status flags
        ↓
10. Configure CS GPIO
        ↓
11. Enable SPI
```

Therefore:

```c
SPI_init();
```

means:

```text
Prepare SPI for communication.
```

It does not perform a data transfer.

---

# 5. GPIO Configuration

SPI requires:

```text
SCK
MOSI
MISO
CS
```

For the current SPI1 example:

```text
PA5 -> SCK
PA6 -> MISO
PA7 -> MOSI
```

CS is controlled separately using a normal GPIO.

Example:

```text
PB6 -> CS
```

Therefore:

```text
PA5 -> SPI1 SCK
PA6 -> SPI1 MISO
PA7 -> SPI1 MOSI
PB6 -> CS
```

## 5.1 SPI GPIO Configuration

Typical SPI GPIO configuration:

```text
Mode       = Alternate Function
Output     = Push Pull
Pull       = No Pull
Speed      = Very High
AF         = SPI Alternate Function
```

Example:

```c
GPIOHandle.GPIO_PinConfig.GPIO_PinMode =
    GPIO_MODE_ALTFN;

GPIOHandle.GPIO_PinConfig.GPIO_PinOPType =
    GPIO_OP_TYPE_PP;

GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl =
    GPIO_NO_PUPD;

GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed =
    GPIO_SPEED_VERYHIGH;
```

The Alternate Function number must be verified from the STM32H7 datasheet for the selected pins.

## 5.2 SPI GPIO Initialization

Example structure:

```c
static void SPI_GPIO_Init(SPI_ChannelType Channel)
{
    GPIO_Handle_t GPIOHandle;

    switch (Channel)
    {
        case SPI_CHANNEL_1:

            GPIOHandle.pGPIOx = GPIOA;

            GPIOHandle.GPIO_PinConfig.GPIO_PinMode =
                GPIO_MODE_ALTFN;

            GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode =
                GPIO_AF7;

            GPIOHandle.GPIO_PinConfig.GPIO_PinOPType =
                GPIO_OP_TYPE_PP;

            GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl =
                GPIO_NO_PUPD;

            GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed =
                GPIO_SPEED_VERYHIGH;

            /* SCK */
            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_5;
            GPIO_Init(&GPIOHandle);

            /* MISO */
            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_6;
            GPIO_Init(&GPIOHandle);

            /* MOSI */
            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_7;
            GPIO_Init(&GPIOHandle);

            break;

        default:
            break;
    }
}
```

---

# 6. SPI Clock Configuration

Before accessing SPI registers, the peripheral clock must be enabled.

Example:

```c
SPI_EnableClock(SPI_CHANNEL_1);
```

The driver selects the correct RCC register internally.

```c
static void SPI_EnableClock(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            SPI1_PCLK_EN();
            break;

        case SPI_CHANNEL_2:
            SPI2_PCLK_EN();
            break;

        case SPI_CHANNEL_3:
            SPI3_PCLK_EN();
            break;

        case SPI_CHANNEL_4:
            SPI4_PCLK_EN();
            break;

        case SPI_CHANNEL_5:
            SPI5_PCLK_EN();
            break;

        case SPI_CHANNEL_6:
            SPI6_PCLK_EN();
            break;

        default:
            break;
    }
}
```

Flow:

```text
SPI Channel
     |
     v
SPI_EnableClock()
     |
     v
RCC
     |
     v
SPI Peripheral Clock
     |
     v
ON
```

---

# 7. Get SPI Peripheral Address

After enabling the clock, obtain the SPI peripheral base address.

```c
SPITx = SPI_GetPeripheral(
            SPI_Config[Index_u32].Channel
        );
```

Function:

```c
static SPI_Reg_Def_t *SPI_GetPeripheral(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            return SPI1;

        case SPI_CHANNEL_2:
            return SPI2;

        case SPI_CHANNEL_3:
            return SPI3;

        case SPI_CHANNEL_4:
            return SPI4;

        case SPI_CHANNEL_5:
            return SPI5;

        case SPI_CHANNEL_6:
            return SPI6;

        default:
            return NULL;
    }
}
```

The resulting pointer allows register access:

```text
SPITx
  |
  +--> SPI_CR1
  +--> SPI_CFG1
  +--> SPI_CFG2
  +--> SPI_CR2
  +--> SPI_SR
  +--> SPI_TXDR
  +--> SPI_RXDR
```

---

# 8. Disable SPI Before Configuration

SPI should remain disabled while configuring the main SPI settings.

```c
SPITx->SPI_CR1 = 0U;
```

Conceptually:

```text
SPI_CR1
   |
   +---- SPE = 0
            |
            v
       SPI Disabled
```

Why?

Because several SPI configuration registers should be configured before enabling the peripheral.

Therefore:

```text
Get SPI address
       ↓
Disable SPI
       ↓
Configure registers
       ↓
Enable SPI
```

---

# 9. Configure SPI_CFG1

`SPI_CFG1` contains configuration related to:

```text
Data Size
FIFO Threshold
DMA
Baud Rate
```

For the current project:

```text
Data Size = 8 bit
FIFO       = 1 frame
TX DMA     = Disabled
RX DMA     = Disabled
Baud Rate  = Configuration value
```

Start with a clean register:

```c
SPITx->SPI_CFG1 = 0U;
```

## 9.1 Data Size

Example:

```c
SPITx->SPI_CFG1 |=
    ((SPI_Config[Index_u32].DataSize & 0x1FU) << 0);
```

For 8-bit data:

```text
DSIZE = 7
```

The H7 SPI register uses the encoded value:

```text
DSIZE = number_of_bits - 1
```

Therefore:

```text
8-bit  -> 7
16-bit -> 15
32-bit -> 31
```

---

## 9.2 FIFO Threshold

For one data frame:

```c
SPITx->SPI_CFG1 |= (0U << 5);
```

Current configuration:

```text
FIFO Threshold = 1 frame
```

---

## 9.3 DMA

DMA is not being used in the first version.

Therefore:

```c
SPITx->SPI_CFG1 &= ~(1U << 14);  /* RXDMAEN */
SPITx->SPI_CFG1 &= ~(1U << 15);  /* TXDMAEN */
```

Result:

```text
RX DMA = Disabled
TX DMA = Disabled
```

---

## 9.4 Baud Rate

The SPI baud-rate prescaler is configured through the `MBR` field.

Example:

```c
SPITx->SPI_CFG1 |=
    ((SPI_Config[Index_u32].BaudRate & 0x07U) << 28);
```

Conceptually:

```text
SPI Kernel Clock
       |
       v
Baud Rate Prescaler
       |
       v
SCK Frequency
```

The actual SPI clock must also satisfy the slave device's maximum SPI frequency.

---

# 10. Configure SPI_CFG2

`SPI_CFG2` contains configuration related to:

```text
Master / Slave
Full / Half Duplex
First Bit
Clock Polarity
Clock Phase
NSS
```

Start with:

```c
SPITx->SPI_CFG2 = 0U;
```

---

## 10.1 Master Mode

For H7 Master:

```c
SPITx->SPI_CFG2 |= (1U << 22);
```

Conceptually:

```text
MASTER = 1

H7
 |
 +---- generates SCK
 |
 +---- controls CS
 |
 +---- starts transfer
```

---

## 10.2 Full Duplex

For full-duplex communication:

```text
MOSI = transmit
MISO = receive
```

Both directions can operate simultaneously.

The current project uses:

```text
Full Duplex
```

---

## 10.3 First Bit

The current configuration is:

```text
MSB First
```

Therefore:

```c
SPITx->SPI_CFG2 &= ~(1U << 26);
```

Conceptually:

```text
MSB
 |
 v
Bit 7 -> Bit 6 -> Bit 5 -> ... -> Bit 0
```

---

## 10.4 Clock Polarity

For:

```text
CPOL = 0
```

the clock is normally idle LOW.

```text
SCK idle = LOW
```

Do not confuse the CPOL bit with the NSS configuration bits.

---

## 10.5 Clock Phase

For:

```text
CPHA = 0
```

the first clock edge is used for sampling according to SPI mode 0 timing.

The current target configuration is:

```text
CPOL = 0
CPHA = 0

SPI Mode 0
```

Both the H7 and F4 must use the same SPI mode.

---

## 10.6 NSS / CS

For the current project, CS is being controlled by a GPIO.

Therefore:

```text
Software controlled CS
```

The sequence becomes:

```text
CS LOW
   ↓
Start SPI transfer
   ↓
Transfer data
   ↓
Wait EOT
   ↓
CS HIGH
```

Important:

Do not reuse the CPOL bit position for NSS configuration.

Each field in `SPI_CFG2` must use its correct register bit definition.

It is better to define named register macros instead of using unexplained numeric bit positions throughout the driver.

---

# 11. Configure SPI_CR2

`SPI_CR2` contains the transfer size.

For example:

```text
TSIZE = Number of data frames
```

Example:

```c
SPITx->SPI_CR2 = 0U;
```

If the driver sends one byte:

```text
TSIZE = 1
```

If the driver sends 10 bytes:

```text
TSIZE = 10
```

This is important because the H7 SPI peripheral uses `TSIZE` to determine the programmed transfer length.

A cleaner runtime design is:

```c
SPI_SetTransferSize(SPITx, Length);
```

rather than hard-coding the transfer length inside `SPI_init()`.

Therefore:

```text
SPI_init()
    |
    +---- static peripheral configuration

SPI_TransmitReceive()
    |
    +---- dynamic transfer size
```

---

# 12. Configure Interrupts

The first SPI driver version is polling based.

Therefore interrupts are disabled:

```c
SPITx->SPI_IER = 0U;
```

Current driver:

```text
Interrupt = Not used
DMA       = Not used
Polling   = Used
```

This keeps the first implementation simple.

Later the driver can be extended:

```text
Polling
   ↓
Interrupt
   ↓
DMA
```

---

# 13. Clear SPI Status Flags

Before starting communication, stale status flags should be cleared.

Example:

```c
SPITx->SPI_IFCR = 0xFFFFFFFFU;
```

The exact writable flag bits should ideally be represented by named macros.

Conceptually:

```text
Previous status
      ↓
Clear flags
      ↓
Fresh transfer
```

This prevents a previous transaction from affecting the next transaction.

---

# 14. Configure CS GPIO

CS is separate from the SPI alternate-function pins.

For example:

```text
PB6 = CS
```

Configure PB6 as:

```text
GPIO Output
Push Pull
No Pull
Very High / suitable speed
```

Initial state:

```text
CS = HIGH
```

because the slave should initially be deselected.

Conceptually:

```text
Initialization:

CS = HIGH

Runtime:

CS = LOW
    |
    +---- transaction
    |
CS = HIGH
```

---

# 15. Enable SPI

After configuration is complete:

```c
SPITx->SPI_CR1 |= (1U << 0);
```

Conceptually:

```text
SPI_CR1
   |
   +---- SPE = 1
            |
            v
       SPI Enabled
```

The complete initialization sequence is now:

```text
GPIO Init
    ↓
Enable SPI Clock
    ↓
Get SPI Peripheral
    ↓
Disable SPI
    ↓
Configure CFG1
    ↓
Configure CFG2
    ↓
Configure CR2
    ↓
Configure Interrupts
    ↓
Clear Flags
    ↓
Configure CS GPIO
    ↓
Enable SPI
```

At this point:

```text
SPI peripheral = READY
```

No data has been transferred yet.

---

# 16. Runtime SPI Transfer Flow

The runtime transfer is separate from initialization.

Recommended API:

```c
SPI_TransmitReceive(
    SPI_ChannelType Channel,
    uint8_t *TxData,
    uint8_t *RxData,
    uint32_t Length
);
```

The sequence is:

```text
1. Get SPI peripheral
        ↓
2. Configure transfer size
        ↓
3. CS = LOW
        ↓
4. Start transfer
        ↓
5. Wait TXP
        ↓
6. Write TXDR
        ↓
7. Wait RXP
        ↓
8. Read RXDR
        ↓
9. Repeat until Length complete
        ↓
10. Wait EOT
        ↓
11. Clear EOT
        ↓
12. CS = HIGH
        ↓
13. Return status
```

---

# 17. Select F4 Slave

The slave is selected by pulling CS LOW.

```c
SPI_CS_Low();
```

Signal:

```text
CS = HIGH
        |
        |  Slave not selected
        |
        v

CS = LOW
        |
        |  Slave selected
        |
        v
     F4 Slave
```

Therefore:

```text
CS LOW = Begin transaction
```

The F4 should detect the active slave-select condition according to its SPI configuration.

---

# 18. Start SPI Transfer

After CS is LOW, the H7 starts the transfer using `CSTART`.

Conceptually:

```text
CS LOW
   ↓
CSTART = 1
   ↓
SPI transfer begins
```

This is different from enabling SPI.

There are two different operations:

```text
SPE
 |
 +---- Enables SPI peripheral


CSTART
 |
 +---- Starts current SPI transfer
```

Therefore:

```text
SPI Enable != Transfer Start
```

This distinction is important.

---

# 19. Wait for TX FIFO Space

Before writing to `TXDR`, check that transmit space is available.

The relevant status condition is:

```text
TXP
```

Conceptually:

```text
TXP = 0
   |
   | TX FIFO not ready
   v
WAIT
   |
   v
TXP = 1
   |
   | TX FIFO has space
   v
WRITE TXDR
```

Polling example conceptually:

```c
while ((SPITx->SPI_SR & SPI_SR_TXP) == 0U)
{
    /* Wait */
}
```

The exact macro should come from your `spi_reg.h`.

---

# 20. Write Data to TXDR

Once TXP indicates that data can be written:

```c
SPITx->SPI_TXDR = TxData[Index];
```

For example:

```text
TxData[0]
   ↓
TXDR
   ↓
SPI
   ↓
MOSI
   ↓
F4
```

At the same time, because SPI is full duplex:

```text
F4
   ↓
MISO
   ↓
SPI
   ↓
RXDR
```

So one SPI write normally causes one SPI receive operation as well.

---

# 21. Wait for RX Data

After transmitting, the H7 waits until received data is available.

The relevant status condition is:

```text
RXP
```

Conceptually:

```text
RXP = 0
   |
   | RX data not ready
   v
WAIT
   |
   v
RXP = 1
   |
   | RX data available
   v
READ RXDR
```

Polling example:

```c
while ((SPITx->SPI_SR & SPI_SR_RXP) == 0U)
{
    /* Wait */
}
```

---

# 22. Read Data from RXDR

When RXP becomes active:

```c
RxData[Index] = SPITx->SPI_RXDR;
```

Data flow:

```text
F4
 |
 | MISO
 v
H7 SPI
 |
 v
RXDR
 |
 v
RxData[Index]
```

For full-duplex communication:

```text
TXDR ---> SPI ---> MOSI ---> F4
TXDR <--- SPI <--- MISO <--- F4
```

The exact direction depends on which signal is being viewed.

---

# 23. Wait for End of Transfer

After all data has been transmitted and received, wait for:

```text
EOT
```

Meaning:

```text
End Of Transfer
```

Conceptually:

```text
Last data frame
      ↓
Transfer complete
      ↓
EOT = 1
```

Polling:

```c
while ((SPITx->SPI_SR & SPI_SR_EOT) == 0U)
{
    /* Wait */
}
```

After detecting EOT, clear the flag using the appropriate `IFCR` bit.

---

# 24. Release F4 Slave

After the complete transfer:

```c
SPI_CS_High();
```

Signal:

```text
CS = LOW
   |
   | Communication active
   |
   v
Transfer complete
   |
   v
CS = HIGH
   |
   | Slave released
   |
   v
Transaction finished
```

This is why CS should normally surround the complete SPI transaction.

---

# 25. Complete SPI Transaction

The complete runtime transaction is:

```text
             SPI TRANSACTION
                    |
                    v
             Configure TSIZE
                    |
                    v
               CS = LOW
                    |
                    v
               CSTART = 1
                    |
                    v
                 TXP ?
                    |
                    v
                Write TXDR
                    |
                    v
                 RXP ?
                    |
                    v
                Read RXDR
                    |
                    v
              More data?
                /       \
              YES       NO
               |         |
               |         v
               |        EOT
               |         |
               |         v
               |      CS = HIGH
               |         |
               +---------+
                         |
                         v
                  Transfer Complete
```

For multiple bytes:

```text
Byte 0
  ↓
TXP
  ↓
TXDR
  ↓
RXP
  ↓
RXDR
  ↓
Byte 1
  ↓
TXP
  ↓
TXDR
  ↓
RXP
  ↓
RXDR
  ↓
...
  ↓
Last Byte
  ↓
EOT
  ↓
CS HIGH
```

---

# 26. SPI Driver API Structure

Do not put every operation inside `SPI_init()`.

Separate initialization APIs from transfer APIs.

Recommended structure:

```text
SPI Driver
│
├── Initialization
│   │
│   ├── SPI_init()
│   ├── SPI_dinit()
│   ├── SPI_EnableClock()
│   ├── SPI_DisableClock()
│   ├── SPI_GetPeripheral()
│   └── SPI_GPIO_Init()
│
├── Configuration
│   │
│   ├── SPI_SetTransferSize()
│   ├── SPI_SetCS()
│   └── SPI_Start()
│
└── Data Transfer
    │
    ├── SPI_Transmit()
    ├── SPI_Receive()
    └── SPI_TransmitReceive()
```

For the first version, however, you do not need to implement every API immediately.

Develop them one by one.

---

# 27. Final Driver Architecture

The final architecture should look like this:

```text
                    APPLICATION
                         |
                         v
              SPI_TransmitReceive()
                         |
             +-----------+-----------+
             |                       |
             v                       v
          CS LOW                Transfer Setup
             |                       |
             +-----------+-----------+
                         |
                         v
                      CSTART
                         |
                         v
                    Polling Loop
                         |
              +----------+----------+
              |                     |
              v                     v
             TXP                   RXP
              |                     |
              v                     v
            TXDR                   RXDR
              |                     |
              +----------+----------+
                         |
                         v
                        EOT
                         |
                         v
                      CS HIGH
                         |
                         v
                  Transfer Complete
```

Initialization is separate:

```text
                    SPI_init()
                        |
        +---------------+---------------+
        |               |               |
        v               v               v
    GPIO Init       Clock Enable    Peripheral
                                        |
                                        v
                                  Disable SPI
                                        |
                                        v
                              +---------+---------+
                              |                   |
                              v                   v
                           CFG1                 CFG2
                              |                   |
                              +---------+---------+
                                        |
                                        v
                                      CR2
                                        |
                                        v
                                      IER
                                        |
                                        v
                                     Clear
                                     Flags
                                        |
                                        v
                                    CS GPIO
                                        |
                                        v
                                   Enable SPI
```

---

# 28. Current Development Status

Based on the current driver implementation:

## Completed

```text
[x] SPI channel configuration
[x] SPI peripheral clock enable
[x] SPI peripheral clock disable
[x] SPI peripheral address mapping
[x] SPI GPIO initialization
[x] SPI CR1 initial configuration
[x] SPI CFG1 configuration
[x] SPI CFG2 configuration started
[x] SPI CR2 configuration
[x] SPI interrupt disable
[x] SPI flag clearing
[x] SPI peripheral enable
```

## Next Development Steps

The next work should be:

```text
1. Verify every SPI_CFG2 bit definition
        ↓
2. Create proper SPI status register definitions
        ↓
3. Create TXP polling API
        ↓
4. Create RXP polling API
        ↓
5. Create TXDR write API
        ↓
6. Create RXDR read API
        ↓
7. Create CS GPIO API
        ↓
8. Create CSTART API
        ↓
9. Create EOT polling API
        ↓
10. Create SPI_TransmitReceive()
        ↓
11. Test H7 → F4 communication
```

---

# Important Register-Level Concept

The SPI driver has two different levels of operation.

## Peripheral Configuration

These are mostly performed during initialization:

```text
RCC
GPIO
CR1
CFG1
CFG2
CR2
IER
IFCR
```

## Runtime Transfer

These are used during communication:

```text
CS
CR1 / CSTART
SR
TXDR
RXDR
IFCR
```

Therefore the overall concept is:

```text
                SPI DRIVER
                    |
        +-----------+-----------+
        |                       |
        v                       v
 CONFIGURATION              TRANSFER
        |                       |
        v                       v
    SPI_init()          SPI_TransmitReceive()
        |                       |
        v                       v
 Configure hardware      Send / Receive data
```

---

# Final 15-Step Communication Flow

The original flow can now be represented cleanly as:

```text
1. Hardware Connection
        ↓
2. Configure GPIO Pins
        ↓
3. Enable SPI Peripheral Clock
        ↓
4. Get SPI Peripheral Address
        ↓
5. Configure SPI
   ├── Master / Slave
   ├── Data Size
   ├── Baud Rate
   ├── CPOL
   ├── CPHA
   ├── First Bit
   ├── Full / Half Duplex
   └── NSS / CS
        ↓
6. Enable SPI
        ↓
7. Select F4 Slave
   └── CS = LOW
        ↓
8. Start SPI Transfer
   └── CSTART
        ↓
9. Wait TXP
   └── TX FIFO has space
        ↓
10. Write TXDR
        ↓
11. Wait RXP
    └── RX data available
        ↓
12. Read RXDR
        ↓
13. Wait EOT
    └── End Of Transfer
        ↓
14. CS = HIGH
        ↓
15. Message Completed
```

The key architectural separation is:

```text
SPI_init()
    =
Prepare SPI

SPI_TransmitReceive()
    =
Perform SPI communication
```

This is the structure we should follow for the remaining H7 SPI driver development.
