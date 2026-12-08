# Bare-Metal SoC Boot and Memory Test Framework

An educational RISC-V bare-metal firmware project developed using C and RISC-V Assembly, running on QEMU without an operating system.

## Features

- RISC-V startup and stack initialization
- .data and .bss initialization
- Memory-mapped UART driver
- RAM read/write tests
- Walking-1 and Walking-0 tests
- Address-pattern and March-style RAM tests
- Machine timer interrupts
- PLIC external interrupt handling
- UART receive interrupts
- UART circular buffer with overflow tracking
- Separate RX and RW ELF load segments

## Technologies

- C
- RISC-V Assembly
- QEMU
- RISC-V GNU Toolchain
- GNU Make
- Linker Scripts
- Memory-Mapped I/O

## Build

    make clean
    make

## Run

    make run

## Validation

Firmware successfully booted and completed its current tests on the QEMU RISC-V virt machine.

## Scope

This is an educational firmware validation project tested in QEMU. It does not claim physical silicon validation or production SoC qualification.