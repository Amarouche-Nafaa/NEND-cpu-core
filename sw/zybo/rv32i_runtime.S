/* Minimal RV32I helper routines needed by the freestanding applications.
 * The CPU has no M extension, so __mulsi3 supplies the low 32 bits of a*b.
 */
    .section .text.__mulsi3, "ax"
    .align 2
    .globl __mulsi3
    .type __mulsi3, @function
__mulsi3:
    mv      t0, a0
    mv      t1, a1
    li      a0, 0
1:  beqz    t1, 2f
    andi    a1, t1, 1
    beqz    a1, 3f
    add     a0, a0, t0
3:  slli    t0, t0, 1
    srli    t1, t1, 1
    j       1b
2:  ret
    .size __mulsi3, .-__mulsi3

/* Unsigned 32-bit division helper emitted by optimizing compilers. */
    .section .text.__udivsi3, "ax"
    .align 2
    .globl __udivsi3
    .type __udivsi3, @function
__udivsi3:
    beqz    a1, 9f
    mv      t0, a0              /* shifting dividend */
    li      t1, 0               /* quotient */
    li      t2, 0               /* remainder */
    li      t3, 32
1:  srli    t4, t0, 31
    slli    t0, t0, 1
    slli    t2, t2, 1
    or      t2, t2, t4
    slli    t1, t1, 1
    bltu    t2, a1, 2f
    sub     t2, t2, a1
    ori     t1, t1, 1
2:  addi    t3, t3, -1
    bnez    t3, 1b
    mv      a0, t1
    ret
9:  li      a0, -1              /* conventional unsigned divide-by-zero result */
    ret
    .size __udivsi3, .-__udivsi3

/* Small freestanding memcpy used for compiler-lowered string initializers. */
    .section .text.memcpy, "ax"
    .align 2
    .globl memcpy
    .type memcpy, @function
memcpy:
    mv      t0, a0
    mv      t1, a1
    mv      t2, a2
1:  beqz    t2, 2f
    lbu     t3, 0(t1)
    sb      t3, 0(t0)
    addi    t0, t0, 1
    addi    t1, t1, 1
    addi    t2, t2, -1
    j       1b
2:  ret
    .size memcpy, .-memcpy
