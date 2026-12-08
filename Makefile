# RISC-V Bare-Metal SoC Framework

CROSS_COMPILE = riscv64-unknown-elf-

CC = $(CROSS_COMPILE)gcc
OBJDUMP = $(CROSS_COMPILE)objdump
SIZE = $(CROSS_COMPILE)size

BUILD_DIR = build
TARGET = $(BUILD_DIR)/firmware.elf

CFLAGS = -march=rv64imac_zicsr -mabi=lp64 \
         -mcmodel=medany \
         -ffreestanding \
         -fno-builtin \
         -fno-stack-protector \
         -fno-pic \
         -Wall -Wextra -O0 \
         -Iinclude

LDFLAGS = -T linker/linker.ld \
          -nostdlib \
          -static \
          -Wl,--build-id=none

OBJECTS = $(BUILD_DIR)/start.o \
          $(BUILD_DIR)/trap.o \
          $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/uart.o \
          $(BUILD_DIR)/memory_test.o \
          $(BUILD_DIR)/timer.o \
          $(BUILD_DIR)/plic.o

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/start.o: boot/start.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/trap.o: boot/trap.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: src/main.c include/uart.h include/memory_test.h include/timer.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/uart.o: drivers/uart.c include/uart.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/memory_test.o: tests/memory_test.c include/memory_test.h include/uart.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/timer.o: drivers/timer.c include/timer.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/plic.o: drivers/plic.c include/plic.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJECTS) -o $@
	$(SIZE) $@

disassemble: $(TARGET)
	$(OBJDUMP) -d $(TARGET)

run: $(TARGET)
	qemu-system-riscv64 -machine virt -m 128M \
		-nographic -bios none -kernel $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean run disassemble
