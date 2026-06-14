# STM32H7 RCC (Reset and Clock Control) Notes

# What is RCC?

RCC stands for:

```text
Reset and Clock Control
```

RCC is one of the most important peripherals inside the STM32 microcontroller.

It is responsible for:

1. Clock generation
2. Clock distribution
3. Peripheral clock enabling
4. Peripheral reset control
5. System clock selection
6. Prescaler configuration

---

# Why RCC is Needed

Every digital peripheral requires a clock signal to operate.

Without clock:

- Registers do not update
- State machines do not run
- Counters do not count
- Communication peripherals do not transfer data

So before using:

- GPIO
- SPI
- UART
- I2C
- TIMERS

The corresponding peripheral clock must be enabled using RCC.

---

# Main Functions of RCC

## 1. Clock Source Selection

RCC selects which clock source the MCU uses.

Common clock sources:

| Clock Source | Meaning |
|---|---|
| HSI | High Speed Internal oscillator |
| HSE | High Speed External crystal oscillator |
| PLL | Phase Locked Loop |

---

## 2. System Clock Distribution

RCC distributes clocks to:

- CPU
- AHB buses
- APB buses
- Peripherals

Clock flow:

```text
Clock Source
    ↓
SYSCLK
    ↓
AHB Clock (HCLK)
    ↓
APB Clock (PCLK)
    ↓
Peripheral Clock
```

---

## 3. Peripheral Clock Enable

Peripherals are disabled by default after reset.

RCC enables clocks for peripherals individually.

Example:

```text
Enable GPIOA Clock
Enable SPI1 Clock
Enable USART1 Clock
```

Without enabling the peripheral clock:

- Peripheral registers may not work correctly
- Peripheral hardware remains inactive

---

## 4. Peripheral Reset Control

RCC can reset peripherals individually.

Example:

```text
Reset SPI
Reset GPIO
Reset USART
```

This returns the peripheral to default reset condition.

---

# STM32H7 Clock Architecture

STM32H7 has multiple buses and clock domains.

Important buses:

| Bus | Used For |
|---|---|
| AHB4 | GPIO peripherals |
| APB1 | Some communication peripherals |
| APB2 | SPI, USART, TIMERS |
| APB4 | Additional peripherals |

GPIO clocks are connected to:

```text
AHB4ENR register
```

---

# RCC Registers

Some important RCC registers:

| Register | Purpose |
|---|---|
| RCC_CR | Clock control register |
| RCC_CFGR | Clock configuration register |
| RCC_AHB4ENR | AHB4 peripheral clock enable |
| RCC_APB1ENR | APB1 peripheral clock enable |
| RCC_APB2ENR | APB2 peripheral clock enable |
| RCC_AHB4RSTR | AHB4 peripheral reset |

---

# Internal and External Clock

## Internal Clock (HSI)

Clock generated inside MCU.

Advantages:

- No external crystal needed
- Starts quickly
- Simple hardware

Disadvantages:

- Less accurate than external crystal

---

## External Clock (HSE)

Clock generated using external crystal oscillator.

Advantages:

- More accurate
- Better timing precision

Disadvantages:

- Requires external hardware

---

# Default Clock After Reset

After reset:

```text
HSI is selected by default
```

The MCU starts running automatically using internal oscillator.

Prescalers are generally configured as:

```text
Divide by 1
```

Meaning:

```text
SYSCLK = HCLK = PCLK
```

unless software changes them.

---

# Prescaler

Prescaler divides clock frequency.

Example:

```text
Input Clock = 100 MHz
Prescaler = 2
Output Clock = 50 MHz
```

Prescalers are used to:

- Reduce peripheral speed
- Reduce power consumption
- Match peripheral limits

---

# GPIO Clock Enable Flow

Before using GPIO:

1. Enable GPIO clock using RCC
2. Configure GPIO registers
3. Use GPIO peripheral

Example flow:

```text
RCC Enable
    ↓
GPIO Configuration
    ↓
GPIO Operation
```

---

# SPI Clock Enable Flow

Before using SPI:

1. Enable GPIO clock
2. Configure SPI pins
3. Enable SPI peripheral clock
4. Configure SPI registers
5. Start SPI communication

---

# Recommended Driver Structure

## Folder Structure

```text
Drivers/
│
├── Inc/
│   ├── stm32h7xx.h
│   ├── stm32h7xx_rcc.h
│   └── stm32h7xx_gpio.h
│
└── Src/
    ├── stm32h7xx_rcc.c
    └── stm32h7xx_gpio.c
```

---

# Recommended API Style

Instead of directly accessing registers everywhere:

Bad approach:

```text
Direct register access in application code
```

Better approach:

```text
RCC_GPIOA_CLK_ENABLE()
```

Advantages:

- Cleaner code
- Better abstraction
- Easier maintenance
- Easier MCU migration

---

# Important Learning Notes

1. Always study register map carefully.
2. Match structure order exactly with reference manual.
3. Enable peripheral clock before configuration.
4. Understand clock tree before advanced driver development.
5. Build drivers layer-by-layer.

---

# Documents Required

For STM32H7A3ZI:

## Reference Manual

```text
RM0455
```

Contains:

- Clock tree
- RCC registers
- Peripheral details
- Register descriptions

---

## Datasheet

Contains:

- Electrical characteristics
- Pinout
- Maximum ratings
- Package details

---

# Final Understanding

RCC is the central clock and reset management block of STM32.

Without RCC:

- Peripherals cannot operate
- Clock distribution cannot happen
- MCU frequency cannot be controlled

Understanding RCC properly is the foundation for:

- GPIO
- SPI
- UART
- I2C
- Timers
- DMA
- RTOS timing

and almost every embedded peripheral.

