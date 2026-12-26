# SPI Driver — Chapter 5: Register Understanding

**Date:** 08-Sep-2026

---

## Table of Contents

1. [SPI Register Architecture](#1-spi-register-architecture)
2. [CR1 — Control Register 1](#2-cr1--control-register-1)
3. [CFG1 — Configuration Register 1](#3-cfg1--configuration-register-1)
4. [DSIZE — Data Size](#4-dsize--data-size)
5. [MBR — Baud Rate Prescaler](#5-mbr--baud-rate-prescaler)
6. [CFG2 — Configuration Register 2](#6-cfg2--configuration-register-2)
7. [Master Mode](#7-master-mode)
8. [CPOL — Clock Polarity](#8-cpol--clock-polarity)
9. [CPHA — Clock Phase](#9-cpha--clock-phase)
10. [First Bit](#10-first-bit)
11. [SR — Status Register](#11-sr--status-register)
12. [TXP — Transmit Packet Available](#12-txp--transmit-packet-available)
13. [RXP — Receive Packet Available](#13-rxp--receive-packet-available)
14. [EOT — End Of Transfer](#14-eot--end-of-transfer)
15. [TXDR — Transmit Data Register](#15-txdr--transmit-data-register)
16. [RXDR — Receive Data Register](#16-rxdr--receive-data-register)
17. [CR2 — Transfer Size](#17-cr2--transfer-size)
18. [How the Registers Connect](#18-how-the-registers-connect)
19. [SPI_Init() Register Flow](#19-spi_init-register-flow)
20. [Next Step](#20-next-step)

---

# 1. SPI Register Architecture

For an STM32H7 SPI peripheral, think about the registers in three major groups:

```text
                    SPI Peripheral
                         |
        +----------------+----------------+
        |                |                |
        v                v                v
   Configuration       Status         Data Transfer
        |                |                |
        v                v                v
      CFG1              SR              TXDR
      CFG2                              RXDR
```

The important registers are:

| Register | Purpose                                                                 |
| -------- | ----------------------------------------------------------------------- |
| `CR1`    | SPI enable/disable and basic control                                    |
| `CFG1`   | Data size, baud-rate prescaler and FIFO configuration                   |
| `CFG2`   | Master/slave, clock polarity, phase, bit order and chip-select behavior |
| `SR`     | SPI status                                                              |
| `TXDR`   | Transmit data                                                           |
| `RXDR`   | Receive data                                                            |
| `IFCR`   | Interrupt/status flag clearing                                          |
| `IER`    | Interrupt enable                                                        |
| `CR2`    | Transfer-size related configuration                                     |

> **Important:** STM32H7 SPI is different from the older SPI peripheral found in many STM32F1/F4 devices. Always use the reference manual for your exact MCU.

---

# 2. CR1 — Control Register 1

The first register to understand is:

```c
SPIx->CR1
```

One of the important fields is:

```text
SPE — SPI Enable
```

Its basic meaning is:

```text
SPE = 0 → SPI disabled
SPE = 1 → SPI enabled
```

Example:

```c
SPIx->CR1 |= SPI_CR1_SPE;
```

Enables SPI.

To disable:

```c
SPIx->CR1 &= ~SPI_CR1_SPE;
```

---

## Why Do We Need SPI Enable?

During initialization, the peripheral should normally be configured before starting communication.

The basic sequence is:

```text
SPI disabled
     |
     v
Configure registers
     |
     +--> Configure SPI mode
     |
     +--> Configure baud rate
     |
     +--> Configure clock polarity
     |
     +--> Configure clock phase
     |
     +--> Configure data size
     |
     v
Configuration complete
     |
     v
SPI enabled
```

This prevents communication from starting while the peripheral is still being configured.

---

# 3. CFG1 — Configuration Register 1

`CFG1` is one of the most important STM32H7 SPI configuration registers.

It contains configuration related to:

* Data size
* Baud-rate prescaler
* FIFO threshold
* DMA-related configuration

Conceptually:

```text
CFG1
+----------------+----------------+----------------+
|     DSIZE      |     FTHLV      |      MBR       |
+----------------+----------------+----------------+
```

The exact bit positions and available values must be taken from the STM32H7 reference manual/header file for the exact SPI peripheral.

---

# 4. DSIZE — Data Size

`DSIZE` determines the size of the SPI data frame.

For example, with an 8-bit frame:

```text
1010 1100
+--------+
  8 bits
```

With a 16-bit frame:

```text
1010 1100 1111 0011
+------------------+
       16 bits
```

Conceptually:

```text
SPI_DataSize
      |
      v
   DSIZE field
      |
      v
SPI knows the data frame size
```

Your configuration structure may contain:

```c
SPI_DataSizeType DataSize;
```

For example:

```c
SPI_DATA_SIZE_8BIT
```

This configuration is eventually converted into the appropriate `DSIZE` value.

---

# 5. MBR — Baud Rate Prescaler

The SPI clock is normally derived from the SPI kernel clock.

For example:

```text
SPI Kernel Clock = 100 MHz
```

Possible prescaling could produce:

```text
100 MHz / 2  = 50 MHz
100 MHz / 4  = 25 MHz
100 MHz / 8  = 12.5 MHz
100 MHz / 16 = 6.25 MHz
```

Conceptually:

```text
SPI Clock
    =
SPI Kernel Clock / Prescaler
```

Therefore:

```c
SPI_BaudRateType BaudRate;
```

could contain:

```c
SPI_BAUDRATE_DIV2
SPI_BAUDRATE_DIV4
SPI_BAUDRATE_DIV8
SPI_BAUDRATE_DIV16
```

These values eventually map to the `MBR` field in `CFG1`.

> The actual SPI kernel clock and available prescaler values must be checked against your STM32H7 clock configuration and reference manual.

---


# 6. CFG2 — Configuration Register 2

`CFG2` contains several important SPI operating-mode settings.

It is associated with settings such as:

- Master/slave mode
- Clock polarity (CPOL)
- Clock phase (CPHA)
- First-bit order (MSB/LSB first)
- Software slave management (SSM)
- Communication direction
- Chip-select signal configuration

Conceptually:

```text
CFG2
+----------+----------+----------+----------+----------+----------+
|  Master  |   CPOL   |   CPHA   | FirstBit |   SSM    |   ...    |
+----------+----------+----------+----------+----------+----------+
```

The exact field names and bit positions must be taken from the STM32H7A3 reference manual (RM0455).

## SSM — Software Slave Management

In `CFG2`, bit 26 is `SSM` (Software Slave Management).

It determines whether the SPI peripheral uses software management for its internal slave-select (NSS) signal.

| SSM | Meaning |
|---:|---|
| 0 | Hardware NSS management |
| 1 | Software NSS management |

When software management is enabled (`SSM = 1`), the `SSI` bit (bit 12 in `CR1`) controls the internal NSS level.

In master mode, it is commonly set high:

```c
/* Enable software slave management */
SPITx->SPI_CFG2 |= (1U << 26);

/* Set internal NSS level high */
SPITx->SPI_CR1 |= (1U << 12);
```

### Why do we use SSM?

When an SPI master communicates with multiple slave devices, the SCK, MOSI and MISO lines can be shared. However, each slave needs a separate Chip Select (CS) signal.

For example:

| MCU GPIO | Slave device |
|---|---|
| PB0 | Slave 1 CS |
| PB1 | Slave 2 CS |
| PB2 | Slave 3 CS |

With software NSS management, we can use GPIO pins to control the external CS signals.

Example:

```c
/* Select Slave 1 */
SLAVE1_CS_LOW();

/* Keep other slaves deselected */
SLAVE2_CS_HIGH();
SLAVE3_CS_HIGH();

/* Communicate with Slave 1 */
SPI_TransmitReceive(data);

/* Deselect Slave 1 */
SLAVE1_CS_HIGH();
```

**Important points:**

1. `SSM = 1` enables software management of the internal NSS signal.
2. `CR1.SSI = 1` sets the internal NSS level high.
3. SSM does not directly drive an external CS GPIO pin.
4. External CS pins must be configured and controlled separately by software when using GPIO-based chip selection.

**For your current STM32H7 project:** Since you are using software-controlled slave selection, setting `SSM = 1` and `SSI = 1` is a common configuration.

**Important coding note:** Use `|=` to set the SSM bit without overwriting other `CFG2` configuration fields.

```c
SPITx->SPI_CFG2 |= (1U << 26);
```


# 7. Master Mode

Your configuration structure contains:

```c
SPI_ModeType Mode;
```

If configured as master:

```c
SPI_MODE_MASTER
```

the STM32 SPI peripheral controls the SPI clock.

Conceptually:

```text
                 MCU
                  |
             SPI Master
                  |
          +-------+-------+
          |               |
         SCK             MOSI
          |               |
          v               v
       +------+        +------+
       |Slave |        |Slave |
       +------+        +------+
```

The master generates:

```text
SCK
```

The slave normally receives the clock from the master.

---

# 8. CPOL — Clock Polarity

`CPOL` determines the idle state of the SPI clock.

## CPOL = 0

```text
SCK idle = LOW
```

## CPOL = 1

```text
SCK idle = HIGH
```

Conceptually:

```text
CPOL = 0

SCK
    ___     ___
___|   |___|   |___
   ^
   |
Idle LOW
```

And:

```text
CPOL = 1

SCK
‾‾‾|___|‾‾‾|___|‾‾‾
   ^
   |
Idle HIGH
```

Your configuration:

```c
SPI_ClockPolarityType ClockPolarity;
```

will eventually control the appropriate CPOL field.

---

# 9. CPHA — Clock Phase

`CPHA` determines which clock edge is used for data sampling.

There are two basic choices:

```text
First clock edge
Second clock edge
```

CPOL and CPHA together determine the SPI mode.

| SPI Mode | CPOL | CPHA |
| -------- | ---: | ---: |
| Mode 0   |    0 |    0 |
| Mode 1   |    0 |    1 |
| Mode 2   |    1 |    0 |
| Mode 3   |    1 |    1 |

Therefore:

```text
SPI Mode
   |
   +---- CPOL
   |
   +---- CPHA
```

For example, if a sensor requires SPI Mode 0:

```text
CPOL = 0
CPHA = 0
```

Both the master and slave must use compatible SPI timing.

---

# 10. First Bit

SPI can transmit the most significant bit first or the least significant bit first.

Consider:

```text
0x95 = 1001 0101
```

## MSB First

```text
1 → 0 → 0 → 1 → 0 → 1 → 0 → 1
^
First bit
```

The leftmost bit is transmitted first.

## LSB First

```text
1 → 0 → 1 → 0 → 1 → 0 → 0 → 1
^
First bit
```

The rightmost bit of the original value is transmitted first.

Your configuration structure contains:

```c
SPI_FirstBitType FirstBit;
```

For example:

```c
SPI_FIRSTBIT_MSB
```

This eventually controls the appropriate bit-order configuration field.

---

# 11. SR — Status Register

Now we move from **configuration** to **status**.

The status register is:

```c
SPIx->SR
```

The difference is important.

Configuration registers answer:

```text
"What should SPI do?"
```

The status register answers:

```text
"What is SPI doing right now?"
```

Think of it as:

```text
CFG1
CFG2
CR1
CR2
   |
   | Configuration
   v
 SPI Peripheral
   |
   | Current state
   v
  SR
```

---

# 12. TXP — Transmit Packet Available

When using polling-based transmission, the driver needs to know whether it can provide another data packet.

Conceptually:

```text
Can I write data to TXDR?
        |
        +---- NO → Wait
        |
        +---- YES → Write TXDR
```

The driver logic is conceptually:

```c
while (!(SPIx->SR & SPI_SR_TXP))
{
    /* Wait */
}

SPIx->TXDR = data;
```

This is the foundation of a polling-based SPI transmit function.

---

# 13. RXP — Receive Packet Available

For reception, the driver needs to know whether received data is available.

Conceptually:

```text
RXP?
 |
 +---- 0 → No received data
 |
 +---- 1 → Received data available
```

Then the driver can read:

```c
data = SPIx->RXDR;
```

So the basic relationship is:

```text
TXP
 |
 +---- TXDR → Transmit


RXP
 |
 +---- RXDR → Receive
```

---

# 14. EOT — End Of Transfer

`EOT` means:

```text
End Of Transfer
```

Conceptually:

```text
START
  |
  v
Transmit data
  |
  v
Transmit data
  |
  v
Transmit data
  |
  v
Transfer complete
  |
  v
EOT = 1
```

This becomes useful when implementing functions such as:

```c
SPI_Transmit()
SPI_Receive()
SPI_TransmitReceive()
```

especially when handling transfers consisting of multiple data units.

---

# 15. TXDR — Transmit Data Register

`TXDR` is used to provide data to the SPI peripheral for transmission.

Example:

```c
SPIx->TXDR = 0x55;
```

Conceptually:

```text
CPU
 |
 | 0x55
 v
TXDR
 |
 v
SPI internal logic
 |
 v
MOSI
 |
 v
SPI Slave
```

Therefore:

```text
TXDR = CPU → SPI → MOSI
```

---

# 16. RXDR — Receive Data Register

`RXDR` is used to obtain received data.

Conceptually:

```text
SPI Slave
    |
    | MISO
    v
SPI Peripheral
    |
    v
RXDR
    |
    v
CPU
```

Example:

```c
uint8_t data;

data = SPIx->RXDR;
```

Therefore:

```text
RXDR = MISO → SPI → CPU
```

Remember:

```text
TXDR → Transmit
RXDR → Receive
```

---

# 17. CR2 — Transfer Size

STM32H7 SPI provides transfer-size handling that is more sophisticated than many older STM32 SPI peripherals.

One important concept is:

```text
Transfer Size
```

For example, suppose you want to transfer:

```text
10 data units
```

The peripheral can be configured with the transfer size.

Conceptually:

```text
CR2
 |
 +---- TSIZE
          |
          v
   Number of data units
   in the transfer
```

This becomes particularly useful when implementing larger SPI transfers.

---

# 18. How the Registers Connect

Now combine everything.

```text
                     SPI Driver
                         |
                         v
                  SPI_ConfigType
                         |
          +--------------+--------------+
          |              |              |
          v              v              v
        CFG1            CFG2            CR2
          |              |              |
          |              |              +--> Transfer size
          |              |
          |              +--> Master/Slave
          |              +--> CPOL
          |              +--> CPHA
          |              +--> First Bit
          |
          +--> Data Size
          +--> Baud Rate
          +--> FIFO configuration

                         |
                         v
                        CR1
                         |
                         +--> SPI Enable

                         |
                         v
                        SR
                         |
              +----------+----------+
              |                     |
              v                     v
             TXP                   RXP
              |                     |
              v                     v
             TXDR                  RXDR
              |                     |
              v                     v
            MOSI                   MISO
```

This is the relationship you need to understand before implementing `SPI_Init()`.

---

# 19. SPI_Init() Register Flow

Your configuration structure:

```c
SPI_ConfigType
```

will eventually be converted into register settings.

The overall flow will be:

```text
SPI_Init(config)
       |
       +--> Enable SPI peripheral clock
       |
       +--> Make sure SPI is disabled
       |
       +--> Configure CFG1
       |       |
       |       +--> Data size
       |       |
       |       +--> Baud rate
       |
       +--> Configure CFG2
       |       |
       |       +--> Master/Slave
       |       |
       |       +--> Clock polarity
       |       |
       |       +--> Clock phase
       |       |
       |       +--> First bit
       |
       +--> Configure CR2
       |       |
       |       +--> Transfer size
       |
       +--> Enable SPI
       |
       v
   SPI Ready
```

---

# 20. Important Driver Design Concept

You should now see the separation between your files.

```text
spi_types.h
     |
     +--> Defines types
     |
     +--> Defines enums
     |
     +--> Defines SPI_ConfigType


spi_config.h
     |
     +--> Configuration declarations


spi_config.c
     |
     +--> Actual configuration values


spi_reg.h
     |
     +--> Register addresses
     +--> Register structures
     +--> Bit definitions


spi.c
     |
     +--> SPI_Init()
     +--> SPI_Enable()
     +--> SPI_Disable()
     +--> SPI_Transmit()
     +--> SPI_Receive()
```

The architecture becomes:

```text
Application
     |
     v
SPI_Config
     |
     v
SPI_Init()
     |
     v
Registers
     |
     v
SPI Hardware
```

---

# 21. What You Should Understand Before Coding

At this stage, you should be able to answer:

### Configuration

```text
Which register controls data size?
        ↓
CFG1

Which register controls baud rate?
        ↓
CFG1

Which register controls master/slave?
        ↓
CFG2

Which register controls CPOL?
        ↓
CFG2

Which register controls CPHA?
        ↓
CFG2

Which register controls first-bit order?
        ↓
CFG2
```

### Enable

```text
Which register enables SPI?
        ↓
CR1
```

### Status

```text
Where do I check transmit readiness?
        ↓
SR

Where do I check received data?
        ↓
SR
```

### Data

```text
Where do I write transmit data?
        ↓
TXDR

Where do I read received data?
        ↓
RXDR
```

### Transfer

```text
Where is transfer size configured?
        ↓
CR2
```

---

# 22. Next Step

Don't implement the complete `SPI_Init()` yet.

The next step should be to study the registers **one by one from your exact STM32H7A3 SPI register definition**:

```text
Chapter 5.1 → CR1
Chapter 5.2 → CFG1
Chapter 5.3 → CFG2
Chapter 5.4 → CR2
Chapter 5.5 → SR
Chapter 5.6 → TXDR / RXDR
Chapter 5.7 → IFCR / IER
```

For every register, understand:

```text
Register
   ↓
Bit field
   ↓
Purpose
   ↓
Possible values
   ↓
spi_types.h mapping
   ↓
How SPI_Init() uses it
```

**The next register to study deeply is `CFG1`**, because it directly connects to the configuration structure you have already created:

```text
SPI_ConfigType
      |
      +---- DataSize ──→ CFG1.DSIZE
      |
      +---- BaudRate ──→ CFG1.MBR
```

That is where your actual register-level driver implementation starts.