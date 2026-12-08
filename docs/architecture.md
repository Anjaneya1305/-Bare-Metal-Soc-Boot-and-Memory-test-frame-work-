 # System Architecture

## Overview

The project implements a bare-metal RISC-V firmware environment running on QEMU's virt machine.

## Boot Flow

1. QEMU loads the firmware ELF.
2. `_start` initializes the stack pointer.
3. Startup code initializes `.data` and clears `.bss`.
4. Execution transfers to `main()`.
5. UART is initialized for serial output.
6. RAM diagnostic tests execute.
7. Machine timer interrupts are tested.
8. PLIC is initialized for external interrupts.
9. UART receive interrupts collect input into a circular buffer.

## Main Components

### Boot
- `boot/start.S`: Startup and memory initialization.
- `boot/trap.S`: Trap entry and register handling.

### Drivers
- `drivers/uart.c`: UART communication.
- `drivers/timer.c`: Machine timer interrupt handling.
- `drivers/plic.c`: External interrupt handling and UART buffering.

### Tests
- `tests/memory_test.c`: RAM diagnostic routines.

### Linker
- `linker/linker.ld`: Memory layout, sections, stack reservation, and ELF segment permissions.

## Execution Environment

- Architecture: RISC-V 64-bit
- Emulator: QEMU virt
- RAM: 128 MB
- Operating system: None
- UART: 16550-compatible interface
- Interrupt controller: PLIC