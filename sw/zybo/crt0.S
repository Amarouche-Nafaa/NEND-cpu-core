/*
 * Bare-metal startup for the NEND RV32I + Zicsr SoC.
 *
 * The FPGA SoC loads the same firmware image into its instruction and data
 * memories.  This startup establishes gp/sp, clears .bss, and calls main.
 * No hosted C runtime or compressed (C) instructions are required.
 */
    .section .text.start, "ax", @progbits
    .globl _start
    .type _start, @function
_start:
    .option push
    .option norelax
    la      gp, __global_pointer$
    .option pop

    la      sp, __stack_top

    /* Clear zero-initialized globals before entering C. */
    la      t0, __bss_start
    la      t1, __bss_end
.Lzero_bss:
    bgeu    t0, t1, .Lbss_done
    sw      zero, 0(t0)
    addi    t0, t0, 4
    j       .Lzero_bss

.Lbss_done:
    call    main

    /* Bare-metal applications normally run forever. If main returns, park. */
.Lhalt:
    j       .Lhalt
    .size _start, .-_start
