# STM32F411 Bare-Metal UART LED Control

A bare-metal embedded firmware project demonstrating UART serial communication and GPIO control using the **STM32F411 microcontroller**.

This project implements USART2 communication through direct memory-mapped peripheral register access without using STM32 HAL or other high-level hardware abstraction libraries.

Users can send serial commands through a terminal to control the onboard LED and receive responses from the STM32.

## Features

- Bare-metal UART communication.
- Direct register-level peripheral programming.
- USART2 configuration.
- 115200 baud rate communication.
- UART character transmission and reception.
- Command-based LED control.
- Serial data echo functionality.
- GPIO output control using BSRR.
- No STM32 HAL dependency.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| STM32F411 Development Board | 1 |
| USB-to-UART Adapter | 1 |
| Jumper Wires | As required |
| Computer | 1 |

## Hardware Configuration

### USART2 Communication

| STM32 Pin | Function |
|---|---|
| PA2 | USART2_TX |
| PA3 | USART2_RX |
| GND | Common Ground |

**Alternate Function:** AF7

**Baud Rate:** 115200 bps

**Configuration:** 8-N-1

### LED Configuration

| STM32 Pin | Function |
|---|---|
| PD12 | LED Output |

## System Architecture

```text
       Serial Terminal
              |
              |
       USB-to-UART
              |
              ▼
       STM32F411
              |
         USART2
         PA2 / PA3
              |
              ▼
       Command Processing
              |
        ┌─────┴─────┐
        │           │
      '1'         '0'
        │           │
        ▼           ▼
     LED ON       LED OFF
        │           │
        └─────┬─────┘
              |
              ▼
       UART Response
```

## UART Configuration

USART2 is configured using direct register access.

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enable GPIO peripheral clocks |
| RCC_APB1ENR | Enable USART2 clock |
| GPIOA_MODER | Configure PA2 and PA3 modes |
| GPIOA_AFRL | Select USART2 Alternate Function 7 |
| GPIOD_MODER | Configure PD12 as output |
| USART2_BRR | Configure baud rate |
| USART2_CR1 | Enable transmitter, receiver and USART |
| USART2_SR | Check UART transmission and reception status |
| USART2_DR | Transmit and receive data |
| GPIOD_BSRR | Set and reset LED output atomically |

## Working Principle

### 1. Peripheral Clock Initialization

Enables GPIOA, GPIOD and USART2 peripheral clocks through RCC registers.

### 2. GPIO Configuration

- PA2 configured as USART2 TX.
- PA3 configured as USART2 RX.
- Both UART pins use Alternate Function 7.
- PD12 configured as a general-purpose output.

### 3. UART Initialization

USART2 is configured for 115200 baud using a 16 MHz peripheral clock, with transmitter and receiver enabled.

### 4. Command Reception

The STM32 continuously monitors the USART status register and waits for incoming data.

### 5. Command Processing

| Command | Action |
|---|---|
| `1` | Turn LED ON |
| `0` | Turn LED OFF |
| Other | Display unknown command |

### 6. UART Response

The received character is echoed back to the serial terminal, followed by a message indicating the LED status.

## Example Serial Output

```text
STM32F411 Ready! Press '1' (ON), '0' (OFF):

1 -> LED ON
0 -> LED OFF
5 -> Unknown command
```
##Output
<img width="1600" height="900" alt="image" src="https://github.com/user-attachments/assets/a34b3d4d-bb71-4926-8c3a-92f7aa6d7f5f" />

## Software Requirements

- STM32F411 Development Board
- STM32CubeIDE or compatible ARM GCC toolchain
- USB-to-UART serial terminal
- Serial terminal application such as PuTTY or Tera Term

## Important Configuration Notes

- The example assumes a 16 MHz HSI clock and a 16 MHz USART2 peripheral clock.
- USART2 uses PA2 and PA3 with AF7.
- Configure the serial terminal to 115200 baud, 8 data bits, no parity and 1 stop bit.
- Use 3.3 V-compatible UART logic and connect the adapter and STM32 grounds together.
- Disable local echo in the terminal if you want to avoid duplicate displayed characters.

## Learning Outcomes

- Understanding STM32 memory-mapped peripheral registers.
- Configuring RCC peripheral clocks.
- Understanding GPIO alternate functions.
- Learning USART2 UART communication.
- Implementing polling-based data transmission and reception.
- Understanding UART status flags such as TXE and RXNE.
- Controlling GPIO outputs using the BSRR register.
- Developing bare-metal embedded firmware without HAL.

## Future Improvements

- UART interrupt-based communication.
- DMA-based UART transmission and reception.
- Command parsing for multiple peripherals.
- UART communication between two STM32 boards.
- UART debugging interface for embedded applications.

## Author

**Hariharan Balakrishnan**

B.E. Electronics and Communication Engineering

Embedded Systems | STM32 | Bare-Metal Programming | Embedded C | ARM Cortex-M4

GitHub: https://github.com/hariharan07-uv

---

*Exploring low-level STM32 peripheral programming and embedded firmware development.*
