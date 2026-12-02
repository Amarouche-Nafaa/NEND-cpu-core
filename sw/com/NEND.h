// Bare-metal helpers for C programs running on NEND (tests/NEND_c_sim_tb.sv)
#ifndef NEND_H
#define NEND_H

#include <stdint.h>

// Simulation MMIO outputs (stores only)
#define NEND_EXIT_ADDR     0x80000000u  // store exit code: 0 = PASS, non-zero = FAIL
#define NEND_PUTC_ADDR     0x80000004u  // store ASCII character to print to console

// Simulation MMIO timer & interrupt devices (high words of mtime/mtimecmp are at +4)
#define NEND_MTIME_ADDR    0x80000008u  // read-only 64-bit cycle counter (+1 per clock)
#define NEND_MTIMECMP_ADDR 0x80000010u  // drives irq_timer_i while mtime >= mtimecmp
#define NEND_IRQ_EXT_ADDR  0x80000018u  // bit 0 drives irq_ext_i  (MEI, cause 11)
#define NEND_IRQ_SOFT_ADDR 0x8000001Cu  // bit 0 drives irq_soft_i (MSI, cause 3)

#define NEND_MMIO(addr) (*(volatile uint32_t *)(addr))

// CSR access by name or number, e.g. csr_read(mcause), csr_write(0x340, x)
#define csr_read(csr)     ({ uint32_t v_; __asm__ volatile("csrr %0, " #csr : "=r"(v_)); v_; })
#define csr_write(csr, v) __asm__ volatile("csrw " #csr ", %0" :: "r"((uint32_t)(v)))
#define csr_set(csr, v)   __asm__ volatile("csrs " #csr ", %0" :: "r"((uint32_t)(v)))
#define csr_clear(csr, v) __asm__ volatile("csrc " #csr ", %0" :: "r"((uint32_t)(v)))

#define MSTATUS_MIE (1u << 3)
#define MIE_MSIE    (1u << 3)
#define MIE_MTIE    (1u << 7)
#define MIE_MEIE    (1u << 11)

static inline void putchar(int c) { NEND_MMIO(NEND_PUTC_ADDR) = (uint32_t)c; }

static inline void puts(const char *s) {
  while (*s) putchar(*s++);
  putchar('\n');
}

// Print a 32-bit word as 8 hex digits (no 0x prefix or newline)
static inline void print_hex(uint32_t x) {
  for (int i = 28; i >= 0; i -= 4) putchar("0123456789abcdef"[(x >> i) & 0xf]);
}

static inline void print_dec(uint32_t x) {
  char buf[10];  // uint32_t max is 4294967295 (10 digits)
  char *p = buf + sizeof buf;

  do {
    *--p = "0123456789"[x % 10];
    x /= 10;
  } while (x > 0);

  while (p < buf + sizeof buf) putchar(*p++);
}

// End simulation immediately with an exit code (returning from main does the same)
static inline __attribute__((noreturn)) void exit(int code) {
  NEND_MMIO(NEND_EXIT_ADDR) = (uint32_t)code;
  for (;;) {}
}

#endif