# Chapter 10: GPIO Alternate Function (AF)

# 10.1 Introduction

So far, we have learned that a GPIO pin can operate in four different modes:

- Input
- Output
- Alternate Function (AF)
- Analog

Among these, **Alternate Function (AF)** is one of the most important modes because it allows the GPIO pin to be controlled by the internal peripherals of the STM32 microcontroller.

Examples of peripherals that use Alternate Function mode include:

- USART / UART
- SPI
- I²C
- CAN / FDCAN
- Timers (PWM, Input Capture, Output Compare)
- SDMMC
- USB
- Ethernet
- FMC
- LTDC
- SAI
- QuadSPI
- Many more...

Without Alternate Function mode, these peripherals would never be able to communicate with the outside world.

The GPIO pin acts as the bridge between an internal peripheral and the external hardware.

---

# 10.2 Why Does Alternate Function Exist?

Every GPIO pin on the STM32 is simply a physical pin connected to the package.

For example,

```
PA2
```

Initially, the hardware does not know what PA2 should do.

Should it

- Read a button?
- Drive an LED?
- Transmit UART data?
- Generate PWM?
- Receive SPI data?

The CPU decides this by configuring the GPIO registers.

For Input, Output and Analog modes, the MODER register is sufficient.

But when we configure

```
MODER = Alternate Function
```

another question immediately arises.

> **Which peripheral should control this pin?**

This is because a single GPIO pin is connected internally to multiple peripherals.

For example,

```
PA2

↓

USART2_TX

TIM5_CH3

LPUART1_TX

SAI2_SD_B

...
```

Obviously,

all these peripherals cannot drive PA2 at the same time.

The hardware therefore requires another register to decide **which peripheral should be connected to the GPIO pin.**

This register is called the **Alternate Function Register (AFR).**

---

# 10.3 What Happens in Alternate Function Mode?

Suppose PA2 is configured as a normal GPIO Output.

```
CPU

↓

GPIO Peripheral

↓

PA2
```

Now,

if the CPU writes

```c
GPIOA->ODR
```

or

```c
GPIOA->BSRR
```

the GPIO peripheral changes the voltage on PA2.

However,

after configuring

```
MODER = Alternate Function
```

the ownership of the pin changes.

```
CPU

↓

USART Peripheral

↓

GPIO Internal Routing

↓

PA2
```

Now,

the GPIO peripheral no longer decides whether PA2 is HIGH or LOW.

Instead,

the selected peripheral controls the pin.

For example,

if USART transmits

```
10110010
```

those bits appear directly on PA2.

The GPIO peripheral simply routes the signal.

---

# 10.4 Why Do We Need the AFR Register?

Setting

```
MODER = Alternate Function
```

only tells the GPIO hardware

> "This pin will now be controlled by another peripheral."

It does **not** tell the hardware **which peripheral** should control it.

For example,

PA2 may support

```
USART2_TX

TIM5_CH3

LPUART1_TX

SAI2_SD_B
```

Without another register,

the GPIO hardware cannot know which peripheral should be connected.

Therefore,

the Alternate Function Register (AFR)

selects the required peripheral.

---

# 10.5 Internal Hardware Architecture

Inside the STM32,

every GPIO pin is connected to several internal peripherals through an internal multiplexer (MUX).

A simplified view is shown below.

```
                        PA2 Pin
                           │
                    -----------------
                    | GPIO Output   |
                    -----------------
                           │
                     Internal MUX
      -----------------------------------------
      | USART | TIMER | SPI | I2C | GPIO | ...
      -----------------------------------------
                    ▲
                    │
             AFR Register Controls MUX
```

The AFR register controls the multiplexer.

Depending on the AF value,

the hardware connects one peripheral to the GPIO pin.

Only one path can be active at a time.

---

# 10.6 Relationship Between MODER and AFR

Both registers perform completely different jobs.

## MODER

MODER answers

> **"How should this GPIO pin operate?"**

Possible answers are

```
00 → Input

01 → Output

10 → Alternate Function

11 → Analog
```

---

## AFR

AFR answers

> **"Which peripheral should control this GPIO pin?"**

Possible answers are

```
AF0

AF1

AF2

...

AF15
```

Each AF number corresponds to a different peripheral depending on the GPIO pin.

Think of it as

```
MODER

↓

Choose the operating mode.

AFR

↓

Choose the peripheral.
```

Both registers are required.

---

# 10.7 Why Can One GPIO Pin Support Multiple Peripherals?

Modern microcontrollers contain many peripherals.

For example,

```
USART1

USART2

USART3

UART4

UART5

SPI1

SPI2

SPI3

TIM1

TIM2

TIM3

TIM4

I2C1

I2C2

CAN

USB

...
```

If every peripheral required dedicated pins,

the microcontroller package would become extremely large.

Instead,

STM32 shares GPIO pins.

For example,

```
PA2

↓

USART2_TX

TIM5_CH3

LPUART1_TX
```

The AFR register selects which one becomes active.

---

# 10.8 On What Basis Do We Configure the AFR Register?

This is the most important concept.

The Alternate Function number is

- NOT calculated
- NOT guessed
- NOT chosen by the programmer

The Alternate Function number is **fixed by the STM32 hardware designers**.

As software engineers,

we simply read this information from the **STM32 Datasheet**.

---

# 10.9 How to Find the Correct AF Number?

Suppose the application requirement is

```
Transmit UART data using USART2.
```

### Step 1

Choose the peripheral.

```
USART2
```

---

### Step 2

Choose the signal.

```
USART2_TX
```

---

### Step 3

Choose the GPIO pin.

For example,

```
PA2
```

---

### Step 4

Open the STM32H7 Datasheet.

Search for

```
Alternate Function Mapping

or

Pin Definitions

or

Alternate Function Table
```

You will find a table similar to the one below.

| Pin | AF0 | AF1 | AF2 | AF3 | AF4 | AF5 | AF6 | AF7 | AF8 | AF9 | AF10 | AF11 | AF12 | AF13 | AF14 | AF15 |
|------|-----|-----|-----|-----|-----|-----|-----|-----|-----|-----|------|------|------|------|------|------|
| PA2 | - | - | TIM5_CH3 | - | - | - | - | USART2_TX | LPUART1_TX | - | - | - | - | - | - | EVENTOUT |

*(The exact mapping depends on the STM32H7 variant. Always verify with the datasheet for your device.)*

Looking at this table,

we conclude

```
USART2_TX

↓

AF7
```

Therefore,

the AFR register must be programmed with

```
AF7
```

---

# 10.10 Another Example

Suppose we want

```
SPI1 Clock
```

We select

```
PA5
```

Again,

open the STM32H7 Datasheet.

Locate PA5 in the Alternate Function table.

For example,

| Pin | AF5 |
|------|------|
| PA5 | SPI1_SCK |

This tells us

```
SPI1_SCK

↓

AF5
```

Therefore,

PA5 must be configured as

```
Alternate Function 5
```

---

# 10.11 Datasheet Configuration Flow

Every Alternate Function configuration follows exactly the same process.

```
Application Requirement
        │
        ▼
Choose Peripheral
        │
        ▼
Choose Peripheral Signal
        │
        ▼
Choose GPIO Pin
        │
        ▼
Open STM32H7 Datasheet
        │
        ▼
Locate Alternate Function Mapping Table
        │
        ▼
Find AF Number
        │
        ▼
Configure MODER = Alternate Function
        │
        ▼
Write AF Number into AFR Register
        │
        ▼
Configure the Peripheral
```

This is the procedure followed in every STM32 driver.

---

# 10.12 Does AFR Configure the Peripheral?

No.

The AFR register **only routes the signal**.

It does not

- Enable USART
- Enable SPI
- Enable Timer
- Configure Baud Rate
- Configure PWM
- Enable CAN

These configurations are performed using the peripheral registers.

AFR only connects the peripheral output to the GPIO pin.

---

# 10.13 Does GPIO Stop Working in AF Mode?

Yes, partially.

Registers such as

```
ODR

BSRR
```

no longer control the output voltage.

The selected peripheral now drives the pin.

However,

some GPIO registers are still used.

Examples include

- OTYPER
- OSPEEDR
- PUPDR

These still affect the electrical characteristics of the pin.

---

# 10.14 Key Points

- Alternate Function allows internal peripherals to use GPIO pins.
- MODER selects Alternate Function mode.
- AFR selects which peripheral controls the GPIO pin.
- AFR controls the internal hardware multiplexer.
- One GPIO pin can support multiple peripherals.
- Only one peripheral can use the GPIO pin at a time.
- AF numbers are fixed by STM32 hardware designers.
- AF numbers are obtained from the STM32H7 Datasheet.
- AF numbers are never calculated.
- AF numbers are never guessed.
- AFR does not configure the peripheral.
- AFR only routes the selected peripheral signal to the GPIO pin.

---

# 10.15 Summary

The complete configuration process for an Alternate Function pin is shown below.

```
Application Requirement
        │
        ▼
Choose Peripheral
        │
        ▼
Choose GPIO Pin
        │
        ▼
Read STM32H7 Datasheet
        │
        ▼
Find AF Number
        │
        ▼
Configure MODER = Alternate Function
        │
        ▼
Configure AFR = AFx
        │
        ▼
Configure Peripheral Registers
        │
        ▼
Peripheral Controls GPIO Pin
        │
        ▼
Signal Appears on External Pin
```

Once you understand this flow, configuring any peripheral such as UART, SPI, I²C, CAN, Timers, USB, or Ethernet becomes straightforward because the same concept is used throughout the STM32 family.