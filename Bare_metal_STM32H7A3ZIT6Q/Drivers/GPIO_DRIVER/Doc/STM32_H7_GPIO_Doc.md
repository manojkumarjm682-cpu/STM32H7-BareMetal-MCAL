# STM32H7 GPIO Driver - Complete Technical Reference

## Table of Contents
1. [Introduction](#introduction)
2. [GPIO Fundamentals](#gpio-fundamentals)
3. [Driver Architecture](#driver-architecture)
4. [Register Map](#register-map)
5. [EXTI Integration](#exti-integration)
6. [API Reference](#api-reference)
7. [Usage Examples](#usage-examples)
8. [Advanced Topics](#advanced-topics)

---

## Introduction

### Overview
This document provides a comprehensive guide to the STM32H7A3ZIT6Q GPIO driver implementation, covering hardware abstraction, interrupt handling, and practical applications.

### Hardware Target
- **MCU**: STM32H7A3ZIT6Q (ARM Cortex-M7)
- **GPIO Ports**: GPIOA - GPIOK (11 ports × 16 pins)
- **Bus**: AHB4 System Resource Domain (SRD)
- **Base Address**: 0x58020000 - 0x580203FF

---

## GPIO Fundamentals

### What is GPIO?

GPIO (General Purpose Input Output) is the primary interface between a microcontroller and the external world.

**Key Capabilities:**
```
┌─────────────────────────────┐
│   GPIO Peripheral           │
├─────────────────────────────┤
│ • Digital Input             │
│ • Digital Output            │
│ • Interrupt Generation      │
│ • Alternate Function Routing│
│ • Analog Signal Support     │
└─────────────────────────────┘
```

### Why Drivers Matter

**Without Driver (Problematic):**
```c
// Low-level register manipulation
GPIOB->MODER |= (1U << 2);
GPIOB->ODR |= (1U << 1);
GPIOB->OSPEEDR |= (3U << 2);
// Difficult to understand
// Error-prone
// Not portable
```

**With Driver (Professional):**
```c
GPIO_Handle_t config = {
    .pGPIOx = GPIOB,
    .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_1,
    .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT,
    .GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH
};
GPIO_Init(&config);
GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
```

---

## Driver Architecture

### Layered Design

```
┌──────────────────────────────────┐
│   Application Layer              │
│   (User Code)                    │
└────────────┬─────────────────────┘
             │
┌────────────▼─────────────────────┐
│   GPIO Driver API                │
│   • GPIO_Init()                  │
│   • GPIO_WriteToOutputPin()      │
│   • GPIO_ReadFromInputPin()      │
│   • GPIO_IRQInterruptConfig()    │
└────────────┬─────────────────────┘
             │
┌────────────▼─────────────────────┐
│   Hardware Abstraction           │
│   • Register Definitions         │
│   • Bit Manipulation             │
│   • Clock Management             │
└────────────┬─────────────────────┘
             │
┌────────────▼─────────────────────┐
│   GPIO Peripheral Registers      │
│   MODER, OTYPER, OSPEEDR,        │
│   PUPDR, IDR, ODR, BSRR, etc.    │
└────────────┬─────────────────────┘
             │
┌────────────▼─────────────────────┐
│   Physical GPIO Pins             │
│   Connected to External Hardware │
└──────────────────────────────────┘
```

### Key Design Principles

1. **Hardware Abstraction**: Hide register complexity from application
2. **Type Safety**: Use structures and enums
3. **Modularity**: Separate concerns (clock, config, I/O)
4. **Scalability**: Support 11 GPIO ports uniformly
5. **Interrupt Support**: Integrated EXTI handling

---

## Register Map

### GPIO Port Base Addresses

| Port | Base Address | Range |
|------|---|---|
| GPIOA | 0x58020000 | 0x58020000 - 0x580203FF |
| GPIOB | 0x58020400 | 0x58020400 - 0x580207FF |
| GPIOC | 0x58020800 | 0x58020800 - 0x58020BFF |
| GPIOD | 0x58020C00 | 0x58020C00 - 0x58020FFF |
| GPIOE | 0x58021000 | 0x58021000 - 0x580213FF |
| GPIOF | 0x58021400 | 0x58021400 | 0x580217FF |
| GPIOG | 0x58021800 | 0x58021800 - 0x58021BFF |
| GPIOH | 0x58021C00 | 0x58021C00 - 0x58021FFF |
| GPIOI | 0x58022000 | 0x58022000 - 0x580223FF |
| GPIOJ | 0x58022400 | 0x58022400 - 0x580227FF |
| GPIOK | 0x58022800 | 0x58022800 - 0x58022BFF |

### Register Offsets (within each port)

| Register | Offset | Size | Purpose |
|----------|--------|------|---------|
| MODER | 0x00 | 32-bit | Mode selection (input, output, alt, analog) |
| OTYPER | 0x04 | 32-bit | Output type (push-pull, open-drain) |
| OSPEEDR | 0x08 | 32-bit | Output speed configuration |
| PUPDR | 0x0C | 32-bit | Pull-up/pull-down configuration |
| IDR | 0x10 | 32-bit | Input data register (read-only) |
| ODR | 0x14 | 32-bit | Output data register |
| BSRR | 0x18 | 32-bit | Bit set/reset register (atomic) |
| LCKR | 0x1C | 32-bit | Port configuration lock |
| AFRL | 0x20 | 32-bit | Alternate function (pins 0-7) |
| AFRH | 0x24 | 32-bit | Alternate function (pins 8-15) |

### Register Structure Definition

```c
typedef struct {
    volatile uint32_t MODER;      // 0x00: Mode Register
    volatile uint32_t OTYPER;     // 0x04: Output Type Register
    volatile uint32_t OSPEEDR;    // 0x08: Output Speed Register
    volatile uint32_t PUPDR;      // 0x0C: Pull-up/Pull-down Register
    volatile uint32_t IDR;        // 0x10: Input Data Register
    volatile uint32_t ODR;        // 0x14: Output Data Register
    volatile uint32_t BSRR;       // 0x18: Bit Set/Reset Register
    volatile uint32_t LCKR;       // 0x1C: Configuration Lock Register
    volatile uint32_t AFR[2];     // 0x20, 0x24: Alternate Function Registers
} GPIO_RegDef_t;
```

---

## GPIO Modes

### Mode 0: Input (Digital)

**Configuration:**
```
MODER[2n+1:2n] = 00
```

**Use Cases:**
- Button reading
- Switch sensing
- Sensor input
- Interrupt sources

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinNumber = GPIO_PIN_13,
    .GPIO_PinMode = GPIO_MODE_INPUT,
    .GPIO_PinPuPdControl = GPIO_PIN_PD  // Pull-down
};
```

### Mode 1: Output (Digital)

**Configuration:**
```
MODER[2n+1:2n] = 01
```

**Use Cases:**
- LED control
- Relay driving
- Signal generation
- Device enable/disable

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinNumber = GPIO_PIN_0,
    .GPIO_PinMode = GPIO_MODE_OUTPUT,
    .GPIO_PinOPType = GPIO_OP_TYPE_PP,  // Push-pull
    .GPIO_PinSpeed = GPIO_SPEED_HIGH
};
```

### Mode 2: Alternate Function

**Configuration:**
```
MODER[2n+1:2n] = 10
```

**Purpose:** Connect pin to a peripheral (UART, SPI, I2C, CAN, etc.)

**Alternate Function Selection:**
```
AFR[n] = alternate function number (0-15)
```

**Common Mappings:**
| Peripheral | AF | Pins |
|------------|-----|------|
| UART1_TX | AF7 | PA9, PB6 |
| UART1_RX | AF7 | PA10, PB7 |
| SPI1_MOSI | AF5 | PA7, PB5 |
| SPI1_MISO | AF5 | PA6, PB4 |
| I2C1_SDA | AF4 | PB7, PB9 |
| I2C1_SCL | AF4 | PB6, PB8 |

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinNumber = GPIO_PIN_9,
    .GPIO_PinMode = GPIO_MODE_ALTFN,
    .GPIO_PinAltFunMode = 7  // UART1_TX
};
```

### Mode 3: Analog

**Configuration:**
```
MODER[2n+1:2n] = 11
```

**Use Cases:**
- ADC input
- DAC output
- Analog signal processing

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinNumber = GPIO_PIN_0,
    .GPIO_PinMode = GPIO_MODE_ANALOG
};
```

---

## Output Configuration

### Output Type (OTYPER Register)

#### Push-Pull (OTYPER[n] = 0)

```
VCC
 ↓
[P-Channel MOSFET]
 ↓
GPIO Pin ←→ External Device
 ↓
[N-Channel MOSFET]
 ↓
GND
```

**Characteristics:**
- Active HIGH and LOW drive capability
- Strong output drive
- Standard for most applications
- Cannot short circuit

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinOPType = GPIO_OP_TYPE_PP
};
```

#### Open-Drain (OTYPER[n] = 1)

```
VCC
 ↓
[External Pull-up Resistor]
 ↓
GPIO Pin ←→ External Device
 ↓
[N-Channel MOSFET]
 ↓
GND
```

**Characteristics:**
- Only active LOW drive
- Requires external pull-up
- Allows wire-OR functionality
- Essential for I2C, 1-Wire

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinOPType = GPIO_OP_TYPE_OD
};
```

### Output Speed (OSPEEDR Register)

| Speed | Value | Max Frequency | Use Case |
|-------|-------|---|---|
| Low | 00 | 8 MHz | Low-speed signals |
| Medium | 01 | 25 MHz | Standard I/O |
| High | 10 | 50 MHz | Fast signals |
| Very High | 11 | 100+ MHz | High-speed signals |

**Impact:**
- Affects EMI and power consumption
- Higher speed = more power consumption
- Choose appropriate speed for application

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinSpeed = GPIO_SPEED_HIGH
};
```

### Pull-Up/Pull-Down (PUPDR Register)

#### Problem: Floating Input

```
Button
  ↓
GPIO Pin
  ↓
Voltage = ?   // Undefined
```

Result: Random readings

#### Solution: Pull-Up (PUPDR[2n+1:2n] = 01)

```
VCC
 ↓
[Internal 40kΩ Resistor]
 ↓
GPIO Pin ←→ Button
 ↓
GND
```

**Behavior:**
- Released button: reads HIGH
- Pressed button: reads LOW

#### Solution: Pull-Down (PUPDR[2n+1:2n] = 10)

```
GPIO Pin ←→ Button
 ↓
[Internal 40kΩ Resistor]
 ↓
GND
```

**Behavior:**
- Released button: reads LOW
- Pressed button: reads HIGH

**Example:**
```c
GPIO_PinConfig_t config = {
    .GPIO_PinPuPdControl = GPIO_PIN_PD  // Pull-down
};
```

---

## EXTI Integration

### External Interrupt Flow

```
Button Press
    ↓
GPIO Pin Change (PC13)
    ↓
SYSCFG Routes PC13 → EXTI13
    ↓
EXTI Detects Edge (Rising/Falling)
    ↓
EXTI Pending Flag Set (CPUPR1)
    ↓
NVIC Receives Interrupt Request
    ↓
Priority Check (IPR Register)
    ↓
Vector Table Lookup
    ↓
EXTI15_10_IRQHandler() Execution
    ↓
Clear Pending Flag
    ↓
Return from Interrupt
```

### EXTI Modes

#### Falling Edge Interrupt (GPIO_MODE_IT_FT)

```
Signal:  1─────────────────0
         ↑ No interrupt     ↓ INTERRUPT
         Released          Pressed
```

**Configuration:**
```c
EXTI->FTSR1 |= (1U << pinNumber);  // Enable falling edge
EXTI->RTSR1 &= ~(1U << pinNumber); // Disable rising edge
```

#### Rising Edge Interrupt (GPIO_MODE_IT_RT)

```
Signal:  0─────────────────1
         ↓ No interrupt    ↑ INTERRUPT
         Pressed          Released
```

**Configuration:**
```c
EXTI->RTSR1 |= (1U << pinNumber);  // Enable rising edge
EXTI->FTSR1 &= ~(1U << pinNumber); // Disable falling edge
```

#### Both Edge Interrupt (GPIO_MODE_IT_RFT)

```
Signal:  1─────────0─────1
         ↑ INTERRUPT     ↑ INTERRUPT
         Press          Release
```

**Configuration:**
```c
EXTI->FTSR1 |= (1U << pinNumber);  // Enable falling edge
EXTI->RTSR1 |= (1U << pinNumber);  // Enable rising edge
```

### SYSCFG EXTICR Mapping

**Problem:** EXTI13 doesn't know which GPIO port to monitor

**Solution:** SYSCFG_EXTICR registers provide mapping

```c
// PC13 → EXTI13 Mapping
SYSCFG->EXTICR[3] &= ~(0xFU << 4);      // Clear bits 7:4
SYSCFG->EXTICR[3] |= (0x2U << 4);       // Set to 0010 (GPIOC)
```

**Port Encoding:**
```
GPIOA = 0x0, GPIOB = 0x1, GPIOC = 0x2, GPIOD = 0x3,
GPIOE = 0x4, GPIOF = 0x5, GPIOG = 0x6, GPIOH = 0x7,
GPIOI = 0x8, GPIOJ = 0x9, GPIOK = 0xA
```

### NVIC Priority Configuration

**ARM Cortex-M Priority Rule:**
```
Priority 0 = HIGHEST
Priority 1 = Next Highest
...
Priority 15 = LOWEST

Lower number = Higher priority
```

**IPR Register Layout:**
```
IRQ40: 40 / 4 = 10 (IPR10)
       40 % 4 = 0 (field 0)

Shift amount = (8 - 4) = 4 bits

Priority 15 → 0xF0 (bits 7:4)
```

**Example:**
```c
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority) {
    uint8_t iprx = IRQNumber / 4;           // Register index
    uint8_t iprx_sec = IRQNumber % 4;       // Field within register
    uint8_t shift_amount = (8 * iprx_sec) + (8 - 4);
    *(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
```

---

## API Reference

### Clock Control

```c
/**
 * @brief Enable or disable GPIO peripheral clock
 * @param pGPIOx: GPIO port base address
 * @param EnorDi: ENABLE or DISABLE
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
```

### Initialization

```c
/**
 * @brief Initialize GPIO pin with specified configuration
 * @param pGPIOHandle: Pointer to GPIO handle structure
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);

/**
 * @brief Reset GPIO port to default state
 * @param pGPIOx: GPIO port base address
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
```

### Input Operations

```c
/**
 * @brief Read single GPIO pin
 * @param pGPIOx: GPIO port base address
 * @param PinNumber: GPIO pin number (0-15)
 * @return Pin state (0 or 1)
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

/**
 * @brief Read entire GPIO port
 * @param pGPIOx: GPIO port base address
 * @return Port value (16-bit)
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
```

### Output Operations

```c
/**
 * @brief Write single GPIO pin
 * @param pGPIOx: GPIO port base address
 * @param PinNumber: GPIO pin number (0-15)
 * @param Value: GPIO_PIN_SET or GPIO_PIN_RESET
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);

/**
 * @brief Write entire GPIO port
 * @param pGPIOx: GPIO port base address
 * @param Value: 16-bit port value
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);

/**
 * @brief Toggle GPIO pin state
 * @param pGPIOx: GPIO port base address
 * @param PinNumber: GPIO pin number (0-15)
 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
```

### Interrupt Management

```c
/**
 * @brief Enable or disable interrupt for EXTI line
 * @param IRQNumber: Interrupt request number
 * @param EnorDi: ENABLE or DISABLE
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);

/**
 * @brief Set priority for interrupt
 * @param IRQNumber: Interrupt request number
 * @param IRQPriority: Priority level (0-15)
 */
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
```

### Utility

```c
/**
 * @brief Convert GPIO base address to port code
 * @param pGPIOx: GPIO port base address
 * @return Port code (0-10 for GPIOA-GPIOK)
 */
uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx);
```

---

## Usage Examples

### Example 1: LED Output

```c
#include "stm32h7xx_gpio.h"

int main(void) {
    // Enable GPIOB clock
    GPIO_PeriClockControl(GPIOB, ENABLE);
    
    // Configure PB0 as output
    GPIO_Handle_t ledConfig = {
        .pGPIOx = GPIOB,
        .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0,
        .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT,
        .GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP,
        .GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH
    };
    GPIO_Init(&ledConfig);
    
    // Blink LED
    while(1) {
        GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
        for(volatile int i = 0; i < 1000000; i++);
        
        GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
        for(volatile int i = 0; i < 1000000; i++);
    }
    
    return 0;
}
```

### Example 2: Button with Interrupt

```c
#include "stm32h7xx_gpio.h"

// Interrupt handler
void EXTI15_10_IRQHandler(void) {
    GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);
    EXTI->CPUPR1 |= (1U << 13);  // Clear pending flag
}

int main(void) {
    // Enable clocks
    GPIO_PeriClockControl(GPIOC, ENABLE);
    GPIO_PeriClockControl(GPIOB, ENABLE);
    SYSCFG_PCLK_EN();
    
    // Configure button (PC13) with falling edge interrupt
    GPIO_Handle_t buttonConfig = {
        .pGPIOx = GPIOC,
        .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13,
        .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT,  // Falling edge
        .GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD
    };
    GPIO_Init(&buttonConfig);
    
    // Configure LED output (PB0)
    GPIO_Handle_t ledConfig = {
        .pGPIOx = GPIOB,
        .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0,
        .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT,
        .GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH
    };
    GPIO_Init(&ledConfig);
    
    // Set interrupt priority and enable
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, 15);  // Lowest priority
    GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10, ENABLE);
    
    while(1) {
        // Wait for interrupt
        __WFI();  // Wait for interrupt
    }
    
    return 0;
}
```

### Example 3: Alternate Function (UART)

```c
#include "stm32h7xx_gpio.h"

int main(void) {
    // Enable GPIOA clock
    GPIO_PeriClockControl(GPIOA, ENABLE);
    
    // Configure PA9 as UART1_TX (AF7)
    GPIO_Handle_t uart_tx = {
        .pGPIOx = GPIOA,
        .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_9,
        .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN,
        .GPIO_PinConfig.GPIO_PinAltFunMode = 7,  // AF7 = UART1
        .GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH
    };
    GPIO_Init(&uart_tx);
    
    // Configure PA10 as UART1_RX (AF7)
    GPIO_Handle_t uart_rx = {
        .pGPIOx = GPIOA,
        .GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_10,
        .GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN,
        .GPIO_PinConfig.GPIO_PinAltFunMode = 7,
        .GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH
    };
    GPIO_Init(&uart_rx);
    
    // UART peripheral can now use PA9/PA10
    return 0;
}
```

---

## Advanced Topics

### Bit Manipulation Techniques

#### Using BSRR (Bit Set/Reset Register)

**Advantages:**
- Atomic operation (no interrupt race conditions)
- Faster than read-modify-write
- Thread-safe

**Set Pin:**
```c
GPIOB->BSRR = (1U << 1);  // Set PB1
```

**Clear Pin:**
```c
GPIOB->BSRR = (1U << (1 + 16));  // Clear PB1 (bit 17)
```

**Traditional (Not Recommended):**
```c
GPIOB->ODR |= (1U << 1);   // Set (not atomic)
GPIOB->ODR &= ~(1U << 1);  // Clear (not atomic)
```

#### Lock Configuration (LCKR)

Prevent accidental GPIO reconfiguration:

```c
// Lock PB1 configuration
GPIOB->LCKR |= (1U << 1);          // Set lock bit
GPIOB->LCKR |= (1U << 16);         // Write lock key
GPIOB->LCKR &= ~(1U << 16);        // Clear lock key
```

### Interrupt Priority Best Practices

```
Priority 0-3   : Critical/Real-Time Tasks
Priority 4-7   : Important Tasks
Priority 8-11  : Standard Tasks
Priority 12-15 : Low-Priority Tasks
```

### GPIO Port Configuration Lock Protection

Used in safety-critical systems to prevent inadvertent changes:

```c
void lock_gpio_configuration(GPIO_RegDef_t *pGPIOx, uint16_t pins) {
    uint32_t lckr = pins;
    pGPIOx->LCKR = lckr;
    pGPIOx->LCKR = lckr | (1U << 16);  // Set LCKK
    pGPIOx->LCKR = lckr;                // Clear LCKK
}
```

---

## Performance Considerations

### Clock Speed Impact on GPIO Speed

| GPIO Speed | Max Frequency | Setup Time | Propagation Delay |
|-----------|---|---|---|
| Low (00) | 8 MHz | Short | Fast |
| Medium (01) | 25 MHz | Medium | Moderate |
| High (10) | 50 MHz | Long | Slower |
| Very High (11) | 100+ MHz | Longest | Slowest |

### Power Consumption Optimization

1. **Use Pull-Ups/Pull-Downs**: Reduce floating input noise
2. **Appropriate Speed Settings**: Lower speed when possible
3. **Minimize Pin Toggle Frequency**: Use peripheral timers
4. **Group Related Pins**: Organize by functionality

---

## Troubleshooting

### Common Issues

| Problem | Cause | Solution |
|---------|-------|----------|
| Pin doesn't respond | Clock not enabled | Call GPIO_PeriClockControl() |
| Reading wrong value | Mode misconfigured | Verify GPIO_PinMode setting |
| Interrupt not firing | IRQ not enabled | Call GPIO_IRQInterruptConfig() |
| Floating input | No pull-up/down | Set GPIO_PinPuPdControl |
| EMI issues | Speed too high | Reduce GPIO_PinSpeed |

---

## Summary

This GPIO driver provides a complete abstraction for GPIO operations on STM32H7A3ZIT6Q microcontroller with support for:

✅ 11 GPIO ports with independent configuration
✅ Multiple pin modes (input, output, alternate, analog)
✅ External interrupt (EXTI) integration
✅ NVIC priority management
✅ Atomic operations using BSRR register
✅ Pull-up/pull-down resistance control
✅ Output type selection (push-pull, open-drain)
✅ Speed configuration for EMI optimization

The layered architecture ensures maintainability, portability, and professional code quality suitable for production systems.

---

**Document Version**: 1.0
**Last Updated**: June 2026
**Author**: Manoj Kumar J M
**Target Platform**: STM32H7A3ZIT6Q / ARM Cortex-M7