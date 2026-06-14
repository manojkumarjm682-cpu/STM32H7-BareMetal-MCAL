# STM32H7A3ZI GPIO Driver

## 1. AHB4 Peripheral Base Address

The GPIO peripherals are connected to the **AHB4 bus** in the STM32H7A3ZI.

```c
#define PERIPH_BASE             0x40000000UL
#define D3_AHB1PERIPH_BASE      0x58020000UL

#define GPIOA_BASE              (D3_AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE              (D3_AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE              (D3_AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE              (D3_AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE              (D3_AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE              (D3_AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE              (D3_AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE              (D3_AHB1PERIPH_BASE + 0x1C00UL)
#define GPIOI_BASE              (D3_AHB1PERIPH_BASE + 0x2000UL)
#define GPIOJ_BASE              (D3_AHB1PERIPH_BASE + 0x2400UL)
#define GPIOK_BASE              (D3_AHB1PERIPH_BASE + 0x2800UL)
```

----------------------------------------------------------

---

![STM32H7 GPIO Memory Map](Adress_of_Peripheral_BPB1.jpeg)