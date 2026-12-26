# STM32H7 ↔ STM32F4 SPI Communication

**Date:** 12-Sep-2026

---

## Table of Contents

1. [Objective](#1-objective)
2. [Boards](#2-boards)
3. [Hardware Connection](#3-hardware-connection)
4. [NUCLEO-F446RE SPI1 Pin Details](#4-nucleo-f446re-spi1-pin-details)
5. [NUCLEO-H7A3ZI-Q SPI Pin Details](#5-nucleo-h7a3zi-q-spi-pin-details)
6. [SPI Signal Description](#6-spi-signal-description)
7. [SPI Mode](#7-spi-mode)
8. [CS/NSS Operation](#8-csnss-operation)
9. [SPI Message Flow](#9-spi-message-flow)
10. [STM32H7 SPI Initialization](#10-stm32h7-spi-initialization)
11. [STM32H7 Transfer Registers](#11-stm32h7-transfer-registers)
12. [Communication Sequence](#12-communication-sequence)
13. [Development Plan](#13-development-plan)
14. [First Communication Test](#14-first-communication-test)

---

# 1. Objective

Establish SPI communication between:

- **STM32H7:** NUCLEO-H7A3ZI-Q
- **STM32F4:** NUCLEO-F446RE

The first communication test will use:

```text
STM32H7 = SPI Master
STM32F4 = SPI Slave
```

Initial SPI configuration:

| Parameter | Configuration |
|---|---|
| Master | STM32H7 |
| Slave | STM32F4 |
| Data Size | 8-bit |
| Bit Order | MSB First |
| SPI Mode | Mode 0 |
| CPOL | 0 |
| CPHA | 0 |
| Transfer | Polling |
| DMA | Not used initially |
| Interrupts | Not used initially |
| CS/NSS | Dedicated GPIO CS |

---

# 2. Boards

## STM32H7

```text
Board : NUCLEO-H7A3ZI-Q
MCU   : STM32H7A3ZIT6Q
Role  : SPI Master
```

## STM32F4

```text
Board : NUCLEO-F446RE
MCU   : STM32F446RE
Role  : SPI Slave
```

---

# 3. Hardware Connection

The physical connection is:

```text
NUCLEO-H7A3ZI-Q                  NUCLEO-F446RE
STM32H7 Master                   STM32F4 Slave
────────────────────────────────────────────────────

SCK       ─────────────────────> D13 / PA5
MISO      <───────────────────── D12 / PA6
MOSI      ─────────────────────> D11 / PA7
CS        ─────────────────────> D10 / PB6
GND       ────────────────────── GND
```

## Signal Direction

```text
SCK

H7 Master ─────────────────────> F4 Slave


MOSI

H7 Master ─────────────────────> F4 Slave


MISO

H7 Master <───────────────────── F4 Slave


CS

H7 Master ─────────────────────> F4 Slave


GND

H7 GND ───────────────────────── F4 GND
```

## Important

SPI is different from UART.

Do not connect:

```text
H7 TX → F4 RX
H7 RX → F4 TX
```

SPI uses:

```text
SCK
MOSI
MISO
CS/NSS
GND
```

---

# 4. NUCLEO-F446RE SPI1 Pin Details

The STM32F446RE uses **SPI1** as the slave peripheral.

## SPI1 Pin Mapping

| SPI Signal | GPIO | Physical Pin No. | Arduino Pin |
|---|---|---:|---|
| SPI1_NSS | PA4 | **32** | D10 |
| SPI1_SCK | PA5 | **33** | D13 |
| SPI1_MISO | PA6 | **34** | D12 |
| SPI1_MOSI | PA7 | **35** | D11 |

Therefore:

```text
SPI1_NSS  → PA4 → Physical Pin 32
SPI1_SCK  → PA5 → Physical Pin 33
SPI1_MISO → PA6 → Physical Pin 34
SPI1_MOSI → PA7 → Physical Pin 35
```

## Current CS Implementation

For this project, the CS line is being handled separately as a GPIO:

```text
PB6 → CS
```

Therefore:

```text
H7 CS GPIO ─────────────────> F4 PB6
```

In this setup:

```text
PA4 = SPI1_NSS alternate-function pin
PB6 = Dedicated GPIO CS
```

We must configure the F4 software consistently with this choice.

---

# 5. NUCLEO-H7A3ZI-Q SPI Pin Details

The STM32H7 is the SPI Master.

The H7 SPI pins selected in the project connect to the corresponding F4 SPI pins:

```text
NUCLEO-H7A3ZI-Q             NUCLEO-F446RE
────────────────────────────────────────────

H7 SCK       ─────────────> PA5 / SPI1_SCK
H7 MOSI      ─────────────> PA7 / SPI1_MOSI
H7 MISO      <───────────── PA6 / SPI1_MISO
H7 CS GPIO   ─────────────> PB6
H7 GND       ────────────── GND
```

The exact H7 physical connector pin numbers depend on the SPI GPIO pins selected in the H7 project.

---

# 6. SPI Signal Description

## 6.1 SCK — Serial Clock

The SPI Master generates the clock.

```text
H7 Master
    |
    | SCK
    ↓
F4 Slave
```

The F4 does not generate the SPI clock.

For an 8-bit transfer, eight clock cycles are required:

```text
SCK:

    ┌─┐   ┌─┐   ┌─┐   ┌─┐   ┌─┐   ┌─┐   ┌─┐   ┌─┐
────┘ └───┘ └───┘ └───┘ └───┘ └───┘ └───┘ └───┘ └──
    1     2     3     4     5     6     7     8
```

---

## 6.2 MOSI — Master Out, Slave In

MOSI means:

```text
Master Out → Slave In
```

Therefore:

```text
H7 ─────────────────────> F4
       MOSI
```

Example:

```text
0x55 = 01010101
```

The H7 shifts these bits onto MOSI while generating SCK.

---

## 6.3 MISO — Master In, Slave Out

MISO means:

```text
Master In ← Slave Out
```

Therefore:

```text
H7 <───────────────────── F4
       MISO
```

The F4 can send data back to the H7 while the H7 is generating the SPI clock.

---

## 6.4 CS — Chip Select

CS selects the F4 slave.

```text
CS = HIGH
```

means:

```text
F4 not selected
```

When H7 wants to communicate:

```text
CS = LOW
```

means:

```text
F4 selected
```

After the transfer:

```text
CS = HIGH
```

means:

```text
F4 released
```

Conceptually:

```text
CS:

───────────────┐                    ┌───────────────
               │                    │
               └────────────────────┘
                  SPI transaction
```

---

# 7. SPI Mode

The first test uses **SPI Mode 0**.

```text
CPOL = 0
CPHA = 0
```

SPI modes:

| SPI Mode | CPOL | CPHA |
|---|---:|---:|
| Mode 0 | 0 | 0 |
| Mode 1 | 0 | 1 |
| Mode 2 | 1 | 0 |
| Mode 3 | 1 | 1 |

For the first H7 ↔ F4 test:

```text
H7:
CPOL = 0
CPHA = 0

F4:
CPOL = 0
CPHA = 0
```

Both devices must use the same SPI mode.

---

# 8. CS/NSS Operation

For the first test, CS is controlled by a normal GPIO.

The sequence is:

```text
CS = HIGH
    ↓
F4 not selected
    ↓
H7 wants to send data
    ↓
CS = LOW
    ↓
F4 selected
    ↓
SPI transfer
    ↓
CS = HIGH
    ↓
Transfer completed
```

Conceptually:

```text
             CS
              |
              ↓

HIGH ─────────┐
              │
              └────────────────────┐
                                   │
                                  HIGH
```

The SPI clock and data are active during the CS LOW period.

---

# 9. SPI Message Flow

Suppose the H7 wants to send:

```text
0x55
```

Binary:

```text
0x55 = 01010101
```

The transfer is:

```text
Application
     |
     | 0x55
     ↓
SPI_TXDR
     |
     ↓
SPI peripheral
     |
     ↓
MOSI
     |
     ↓
STM32F4 SPI1
     |
     ↓
Receive 0x55
```

The H7 generates the clock:

```text
H7 SCK
   |
   ├── Clock 1
   ├── Clock 2
   ├── Clock 3
   ├── Clock 4
   ├── Clock 5
   ├── Clock 6
   ├── Clock 7
   └── Clock 8
```

One 8-bit data frame is transferred during these clock cycles.

---

# 10. STM32H7 SPI Initialization

`SPI_init()` is responsible for making the H7 SPI peripheral ready.

The initialization sequence is:

```text
SPI_init()
    |
    ├── Enable SPI peripheral clock
    |
    ├── Get SPI peripheral address
    |
    ├── Disable SPI
    |
    ├── Configure Data Size
    |
    ├── Configure FIFO Threshold
    |
    ├── Configure Baud Rate
    |
    ├── Configure Master Mode
    |
    ├── Configure CPOL
    |
    ├── Configure CPHA
    |
    ├── Configure First Bit
    |
    ├── Configure NSS strategy
    |
    └── Enable SPI
```

Important:

`SPI_init()` does **not** send the SPI message.

It only prepares the SPI peripheral.

---

# 11. STM32H7 Transfer Registers

The important registers during the transfer are:

| Register | Purpose |
|---|---|
| `SPI_CR1` | SPI enable and transfer start |
| `SPI_CR2` | Transfer size |
| `SPI_CFG1` | Data size, FIFO threshold, baud rate |
| `SPI_CFG2` | Master, CPOL, CPHA, NSS, etc. |
| `SPI_SR` | SPI status flags |
| `SPI_TXDR` | Transmit data |
| `SPI_RXDR` | Receive data |

Important transfer-related fields:

```text
CR1
 └── CSTART

CR2
 └── TSIZE

SR
 ├── TXP
 ├── RXP
 ├── EOT
 └── Other status flags

TXDR
 └── Transmit data

RXDR
 └── Receive data
```

---

# 12. Communication Sequence

The complete H7 Master → F4 Slave sequence will eventually be:

```text
                    STM32H7
                  SPI MASTER
                       |
                       |
                  SPI_init()
                       |
                       ↓
              SPI peripheral ready
                       |
                       ↓
                   CS = LOW
                       |
                       ↓
                  Configure TSIZE
                       |
                       ↓
                    CSTART
                       |
                       ↓
                 Wait for TXP
                       |
                       ↓
                 Write TXDR
                       |
                       ↓
             SPI generates SCK
                       |
                       ↓
             Data travels on MOSI
                       |
                       ↓
                    STM32F4
                  SPI1 SLAVE
                       |
                       ↓
                 Receive data
                       |
                       ↓
                 Transfer complete
                       |
                       ↓
                   CS = HIGH
```

---

# 13. Development Plan

| Step | Task | Status |
|---:|---|---|
| 1 | H7 ↔ F4 physical wiring | ✅ Done |
| 2 | H7 GPIO Alternate Function | ✅ Done |
| 3 | F4 SPI1 GPIO configuration | ⬅️ |
| 4 | H7 SPI clock enable | ✅ Done |
| 5 | SPI register structure | ✅ Done |
| 6 | Data size | ✅ Done |
| 7 | FIFO threshold | ✅ Done |
| 8 | Baud rate | ✅ Done |
| 9 | Master configuration | ✅ Done |
| 10 | CPOL | ⬅️ Next |
| 11 | CPHA | |
| 12 | First-bit configuration | |
| 13 | NSS/CS configuration | |
| 14 | SPI Enable | |
| 15 | Transfer Size (`TSIZE`) | |
| 16 | Start Transfer (`CSTART`) | |
| 17 | TX status (`TXP`) | |
| 18 | Write `TXDR` | |
| 19 | RX status (`RXP`) | |
| 20 | Read `RXDR` | |
| 21 | End Of Transfer (`EOT`) | |
| 22 | CS release | |
| 23 | H7 → F4 test | |
| 24 | F4 → H7 test | |
| 25 | Full bidirectional communication | |

---

# 14. First Communication Test

The first target is intentionally simple.

The H7 sends:

```text
0x55
```

The F4 receives:

```text
0x55
```

Expected flow:

```text
H7
 |
 | CS LOW
 |
 | CSTART
 |
 | TXDR = 0x55
 |
 | SPI clock generated
 |
 | MOSI = 01010101
 |
 ↓
F4
 |
 | SPI1 receives 0x55
 |
 ↓
F4 verifies received value
 |
H7
 |
 | CS HIGH
 |
 ↓
Transfer complete
```

Once the single-byte transfer works reliably, the next stages are:

```text
Single byte
     ↓
Multiple bytes
     ↓
F4 → H7 response
     ↓
Bidirectional message
     ↓
SPI driver API
     ↓
FreeRTOS integration
     ↓
DMA
```

---

# Final Hardware Summary

```text
┌──────────────────────────┐
│      NUCLEO-H7A3ZI-Q     │
│       STM32H7 MASTER     │
│                          │
│   SCK  ──────────────────┼──────────> PA5 / F4
│   MOSI ──────────────────┼──────────> PA7 / F4
│   MISO <─────────────────┼─────────── PA6 / F4
│   CS   ──────────────────┼──────────> PB6 / F4
│   GND  ──────────────────┼─────────── GND
└──────────────────────────┘
                         │
                         │
                         ▼
┌──────────────────────────┐
│      NUCLEO-F446RE       │
│       STM32F4 SLAVE      │
│                          │
│   PA5 / SPI1_SCK         │
│   PA6 / SPI1_MISO        │
│   PA7 / SPI1_MOSI        │
│   PB6 / CS               │
│   GND                    │
└──────────────────────────┘
```