# Startup code for NEND RV32I + Zicsr:
# Set up gp and sp, zero .bss, call main, then write main's return code
# to NEND_EXIT_ADDR (0x80000000) to finish simulation.

    .section .text.start, "ax"
    .globl _start
_start:
    .option push
    .option norelax
    la      gp, __global_pointer$
    .option pop
    la      sp, __stack_top

    # Zero .bss one 32-bit word at a time (linker script aligns both ends to 4)
    la      t0, __bss_start
    la      t1, __bss_end
1:  bgeu    t0, t1, 2f
    sw      zero, 0(t0)
    addi    t0, t0, 4
    j       1b
2:
    call    main

    # Report exit code (0 = PASS, non-zero = FAIL)
    li      t0, 0x80000000
    sw      a0, 0(t0)
3:  j       3b