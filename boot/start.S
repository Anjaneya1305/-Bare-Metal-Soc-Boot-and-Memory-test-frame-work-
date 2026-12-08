.section .text.init
.globl _start

_start:
    # Initialize stack pointer
    la sp, _stack_top

    # Copy initialized data section
    la t0, __data_load_start
    la t1, __data_start
    la t2, __data_end

copy_data:
    bgeu t1, t2, clear_bss
    lbu t3, 0(t0)
    sb t3, 0(t1)
    addi t0, t0, 1
    addi t1, t1, 1
    j copy_data

    # Clear uninitialized data section
clear_bss:
    la t0, __bss_start
    la t1, __bss_end

clear_bss_loop:
    bgeu t0, t1, call_main
    sb zero, 0(t0)
    addi t0, t0, 1
    j clear_bss_loop

    # Start C firmware
call_main:
    call main

hang:
    j hang
