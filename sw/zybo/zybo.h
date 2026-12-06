#ifndef ZYBO_NEND_H
#define ZYBO_NEND_H

#include <stdint.h>

/* FPGA SoC memory map. Keep in sync with src/fpga/nend_zybo_soc.sv. */
#define ZYBO_MMIO_BASE       0x40000000u
#define ZYBO_GPIO_IN         (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x004u))
#define ZYBO_IRQ_ACK         (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x008u))
#define ZYBO_MTIME_LO        (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x010u))
#define ZYBO_MTIME_HI        (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x014u))
#define ZYBO_MTIMECMP_LO     (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x018u))
#define ZYBO_MTIMECMP_HI     (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x01Cu))
#define ZYBO_VIDEO_MODE      (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x100u))
#define ZYBO_VIDEO_VAL0      (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x104u))
#define ZYBO_VIDEO_VAL1      (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x108u))
#define ZYBO_VIDEO_VAL2      (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x10Cu))
#define ZYBO_VIDEO_TEXT(n)   (*(volatile uint32_t *)(ZYBO_MMIO_BASE + 0x110u + ((uint32_t)(n) << 2)))
#define ZYBO_LIFE_BASE       0x40001000u
#define ZYBO_LIFE_CELL(n)    (*(volatile uint32_t *)(ZYBO_LIFE_BASE + ((uint32_t)(n) << 2)))

#define MSTATUS_MIE          (1u << 3)
#define MIE_MTIE             (1u << 7)
#define MIE_MEIE             (1u << 11)
#define MCAUSE_IRQ_TIMER     0x80000007u
#define MCAUSE_IRQ_EXT       0x8000000Bu

#define csr_read(csr) \
    ({ uint32_t value_; __asm__ volatile ("csrr %0, " #csr : "=r" (value_)); value_; })
#define csr_write(csr, value) \
    __asm__ volatile ("csrw " #csr ", %0" :: "r" ((uint32_t)(value)) : "memory")
#define csr_set(csr, value) \
    __asm__ volatile ("csrs " #csr ", %0" :: "r" ((uint32_t)(value)) : "memory")

/* Read mtime without accepting a torn high/low value at the 32-bit rollover. */
static inline uint64_t zybo_mtime_read(void)
{
    uint32_t high_before;
    uint32_t low;
    uint32_t high_after;

    do {
        high_before = ZYBO_MTIME_HI;
        low = ZYBO_MTIME_LO;
        high_after = ZYBO_MTIME_HI;
    } while (high_before != high_after);

    return ((uint64_t)high_after << 32) | low;
}

/*
 * Move mtimecmp out of the way before changing its halves. This prevents a
 * transient compare match while software is updating the 64-bit register.
 */
static inline void zybo_mtimecmp_write(uint64_t value)
{
    ZYBO_MTIMECMP_HI = 0xFFFFFFFFu;
    ZYBO_MTIMECMP_LO = (uint32_t)value;
    ZYBO_MTIMECMP_HI = (uint32_t)(value >> 32);
}

/* Write one 32-character ASCII status line to the VGA text overlay. */
static inline void zybo_video_text_write(const char *text)
{
    uint32_t word_index;
    uint32_t lane;
    uint32_t packed;
    uint32_t ended = 0;

    for (word_index = 0; word_index < 8; ++word_index) {
        packed = 0x20202020u;
        for (lane = 0; lane < 4; ++lane) {
            uint8_t ch = 0x20u;
            if (!ended) {
                ch = (uint8_t)text[word_index * 4u + lane];
                if (ch == 0u) {
                    ended = 1;
                    ch = 0x20u;
                }
            }
            packed &= ~(0xFFu << (lane * 8u));
            packed |= ((uint32_t)ch << (lane * 8u));
        }
        ZYBO_VIDEO_TEXT(word_index) = packed;
    }
}

static inline void interrupts_enable(void (*handler)(void), uint32_t sources)
{
    csr_write(mtvec, (uint32_t)handler);
    csr_write(mie, sources);
    csr_set(mstatus, MSTATUS_MIE);
}

#endif
