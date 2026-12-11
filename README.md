# STM32F401 Non-Blocking LED Chaser

Bare-metal firmware written in pure C (CMSIS) for **STM32F401CCU6 (Black Pill)**. Implements a non-blocking 5-LED running light with cyclic speed control via a tactile button.

## Key Engineering Concepts
* **Non-Blocking Timing (`SysTick`):** Configured a 1 ms system tick interrupt (`16 MHz / 16000`) to schedule tasks independently without blocking `delay()` loops.
* **External Interrupt & Debouncing (`EXTI1`):** Configured `PB1` with an internal Pull-Up resistor (`PUPDR`) and hardware external interrupt (`EXTI1` on falling edge) with a 200 ms software debounce filter inside `EXTI1_IRQHandler`.
* **Multi-Port GPIO Control:** Synchronized outputs across `GPIOA` (`PA8`) and `GPIOB` (`PB12`–`PB15`).

## Hardware Pinout

| Pin | Mode | Function |
| :--- | :--- | :--- |
| `PB1` | Input (Pull-Up) | Tactile button to `GND` (switches speed: 300 ms → 100 ms → 30 ms) |
| `PA8` | Output (Push-Pull) | LED 1 via 220Ω resistor |
| `PB12` – `PB15` | Output (Push-Pull) | LEDs 2–5 via 220Ω resistors |

## Hardware Setup

![Breadboard Overview](chaser1.jpg)

![Close-up Wiring](chaser2.jpg)
