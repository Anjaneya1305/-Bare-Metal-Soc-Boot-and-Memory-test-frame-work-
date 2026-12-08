  # Firmware Test Plan

## 1. Boot and Initialization Tests

| Test | Expected Result | Status |
|---|---|---|
| RISC-V startup | Firmware enters main() | PASS |
| .data initialization | Initialized data is valid | PASS |
| .bss initialization | Zero-initialized data is cleared | PASS |

## 2. RAM Diagnostic Tests

| Test | Purpose | Status |
|---|---|---|
| Single-address read/write | Verify basic RAM access | PASS |
| RAM pattern test | Verify data patterns | PASS |
| Walking-1 test | Detect stuck-at-zero behavior | PASS |
| Walking-0 test | Detect stuck-at-one behavior | PASS |
| Address-pattern test | Check address-dependent patterns | PASS |
| March-style test | Simplified memory diagnostic | PASS |

## 3. Interrupt Tests

| Test | Expected Result | Status |
|---|---|---|
| Machine timer | Timer interrupt is received | PASS |
| PLIC initialization | External interrupt controller initializes | PASS |
| UART receive interrupt | Incoming characters are received | PASS |

## 4. UART Buffer Test

- Receive user-entered serial data.
- Store characters in a 64-byte circular buffer.
- Track dropped characters when the buffer is full.
- Retrieve buffered data and print it.

Observed QEMU test run:
- Characters stored: 20
- Characters dropped: 0
- Buffered input was printed successfully.

## 5. Test Environment

- QEMU RISC-V virt machine
- 128 MB emulated RAM
- RISC-V 64-bit firmware
- No operating system

## 6. Limitations

These results demonstrate functional behavior in QEMU. They do not establish physical RAM reliability, silicon correctness, or production-level SoC qualification.
