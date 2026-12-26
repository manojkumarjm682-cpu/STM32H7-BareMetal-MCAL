# Chapter 4: SPI Implementation — Initial Setup

## Table of Contents

1. [Introduction](#1-introduction)
2. [SPI Driver Initial Structure](#2-spi-driver-initial-structure)
3. [Step 1 — Enable SPI Clock](#3-step-1--enable-spi-clock)
4. [Step 2 — Configure SPI GPIO](#4-step-2--configure-spi-gpio)
5. [Step 3 — SPI Peripheral Configuration](#5-step-3--spi-peripheral-configuration)
6. [Initial SPI Initialization Flow](#6-initial-spi-initialization-flow)
7. [What We Have Implemented](#7-what-we-have-implemented)
8. [Next Step](#8-next-step)

---

# 1. Introduction

We will now start implementing the SPI driver on the STM32F7.

Instead of studying all SPI registers first, we will develop the driver step by step.

The approach is:

```text
Implement
   ↓
Understand the Register
   ↓
Implement the Next Step
   ↓
Understand the Register
```

Our first goal is not to transmit data.

First, we need to make the SPI peripheral ready.

The initial sequence is:

```text
RCC
 ↓
Enable SPI Clock
 ↓
GPIO
 ↓
Configure SPI Pins
 ↓
SPI Peripheral
 ↓
Configure SPI
```

---

# 2. SPI Driver Initial Structure

We will keep the driver simple initially.

A possible structure is:

```text
SPI_DRIVER
 |
 +-- spi.h
 |
 +-- spi.c
 |
 +-- spi_private.h
 |
 +-- spi_cfg.h
```

For the first implementation, we can start with:

```c
void SPI_Init(void);
```

memory session for the Config structure 
![alt text](image-1.png)

![alt text](image-2.png)
Later, the driver can become more configurable.

For example:

```c
void SPI_Init(uint8_t channel);
```

or an AUTOSAR-style configuration structure.

But initially, we will keep the implementation simple so that we can understand the hardware properly.

---

# 3. Step 1 — Enable SPI Clock

Before configuring SPI registers, we must enable the SPI peripheral clock.

The clock is controlled by the RCC peripheral.

The flow is:

```text
RCC
 |
 +---- Enable SPI Clock
              |
              v
        SPI Peripheral
```

Without the peripheral clock:

```text
SPI Clock = OFF
```

and the SPI peripheral cannot operate.
![alt text](image.png)
---

STEP 1 : Disble the SPI in the SPI1_CR1 before configure the CFG regesters 
then enable it ![alt text](image-3.png)



STEP 2 : 


## 3.1 RCC Register

The RCC peripheral contains registers that control clocks for different peripherals.

For SPI, the required RCC register depends on the SPI instance.

For example:

```text
SPI1
SPI2
SPI3
...
```

may belong to different APB buses.

Therefore, the first thing we must identify is:

```text
Which SPI instance are we using?
        ↓
Which APB bus?
        ↓
Which RCC register?
        ↓
Which RCC enable bit?
```

For our driver, we will use **SPI1** as the initial example.

---

## 3.2 Example Clock Enable

The implementation will look conceptually like:

```c
RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
```

The important part is not memorizing this line.

Understand what happens:

```text
RCC->APB2ENR
      |
      +---- SPI1EN = 1
                    |
                    v
              SPI1 Clock ON
```

After this:

```text
SPI1 peripheral clock = ENABLED
```

---

## 3.3 First Driver Function

We can isolate clock configuration into a function:

```c
static void SPI_ClockEnable(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
}
```

Then:

```c
void SPI_Init(void)
{
    SPI_ClockEnable();
}
```

At this stage, we have not configured SPI itself.

We have only supplied the peripheral clock.

---

# 4. Step 2 — Configure SPI GPIO

After enabling the SPI clock, we need to configure the SPI pins.

For SPI1, we need:

```text
MOSI
MISO
SCK
```

and later:

```text
CS
```

For our initial implementation:

```text
MOSI → Alternate Function
MISO → Alternate Function
SCK  → Alternate Function
CS   → GPIO Output
```

---

## 4.1 GPIO Clock

GPIO peripherals also need their clocks enabled.

Therefore, before configuring the SPI pins:

```text
Enable GPIO Clock
        ↓
Configure GPIO
```

For example, if the SPI pins are located on GPIOA:

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
```

The exact GPIO port depends on the SPI pin mapping selected for the STM32F7 device.

---

## 4.2 Configure GPIO Mode

SPI pins need to use the Alternate Function mode.

GPIO mode options include:

```text
00 → Input
01 → General Purpose Output
10 → Alternate Function
11 → Analog
```

For SPI:

```text
MOSI → Alternate Function
MISO → Alternate Function
SCK  → Alternate Function
```

Therefore:

```text
MODER
 |
 +---- MOSI → 10
 +---- MISO → 10
 +---- SCK  → 10
```

---

## 4.3 Configure Alternate Function

Selecting Alternate Function mode is not enough.

The GPIO must also be connected to the correct peripheral function.

Conceptually:

```text
GPIO Pin
   |
   +---- AF Selection
             |
             v
           SPI1
```

For example:

```text
GPIO
 |
 +---- Alternate Function
            |
            v
          SPI1
```

The exact AF number is device and pin dependent.

We must therefore check the STM32F7 datasheet for the selected pins.

---

## 4.4 Configure GPIO Speed

SPI can operate at relatively high frequencies.

Therefore, the GPIO output speed must be configured appropriately.

The relevant GPIO configuration is:

```text
OSPEEDR
```

For the SPI output signals:

```text
MOSI
SCK
```

we configure an appropriate GPIO speed.

The exact setting depends on the target STM32F7 device and intended SPI frequency.

---

## 4.5 Configure Pull-Up / Pull-Down

The GPIO pull configuration is controlled using:

```text
PUPDR
```

For the initial SPI configuration, we can normally use:

```text
No Pull
```

unless the connected SPI device requires a specific idle state.

The SPI slave datasheet should ultimately determine the required external or internal pull configuration.

---

# 5. Step 3 — SPI Peripheral Configuration

Once:

```text
SPI Clock
```

and:

```text
GPIO
```

are configured, we can configure the SPI peripheral itself.

The next registers are:

```text
SPI_CR1
SPI_CR2
```

At this stage we will configure the basic SPI operating mode.

The configuration will eventually include:

```text
Master Mode
Clock Polarity
Clock Phase
Clock Prescaler
Data Size
Bit Order
NSS Configuration
```

But we will add these one by one.

---

# 6. Initial SPI Initialization Flow

Our driver will gradually evolve into:

```text
SPI_Init()
    |
    +---- Enable GPIO Clock
    |
    +---- Configure GPIO
    |
    +---- Enable SPI Clock
    |
    +---- Configure SPI_CR1
    |
    +---- Configure SPI_CR2
    |
    +---- Enable SPI
    |
    +---- SPI Ready
```

For now, only the first two hardware stages are implemented:

```text
SPI_Init()
    |
    +---- Enable GPIO Clock
    |
    +---- Configure GPIO
    |
    +---- Enable SPI Clock
    |
    +---- STOP
```

We are intentionally stopping here.

We will not write TX or RX code yet.

---

# 7. What We Have Implemented

At this point:

```text
                  STM32F7

                   RCC
                    |
          +---------+---------+
          |                   |
     GPIO Clock          SPI Clock
          |                   |
          v                   v
        GPIO                SPI
          |                   |
          |                   |
          +--------+----------+
                   |
                   v
              SPI Pins Ready
```

The driver has performed:

```text
1. GPIO peripheral clock enabled
2. SPI peripheral clock enabled
3. SPI pins configured for Alternate Function
```

The SPI peripheral itself is **not yet fully configured**.

---

# 8. Next Step

The next implementation step is:

## Configure SPI Control Register

We will start configuring:

```text
SPI_CR1
```

one field at a time.

The first configuration will be:

```text
Master Mode
```

Then we will configure:

```text
CPOL
CPHA
Baud Rate Prescaler
Data Size
Bit Order
NSS
```

After that:

```text
SPI Enable
```

Only when the peripheral is configured will we move to:

```text
SPI TX — Polling
```

The final flow will become:

```text
RCC
 ↓
GPIO
 ↓
SPI_CR1
 ↓
SPI_CR2
 ↓
SPI Enable
 ↓
SPI TX
 ↓
SPI RX
```

And we will understand **each register while implementing it**, rather than memorizing the register table first.
