// Traps: every exception NEND raises, timer/external/software interrupts,
// masked IRQ visibility in mip, vectored mtvec mode, FENCE, and CSR read/write checks.
// Any failing check prints its ID and trap state, then exits with that ID.
#include "NEND.h"

#define INTERRUPT 0x80000000u

static volatile uint32_t trap_count, last_cause, last_tval, last_epc;
static volatile uint32_t vectored_hits;
static uint32_t expected_count;
static volatile uint32_t buf[2];

static void timer_off(void) {
  NEND_MMIO(NEND_MTIMECMP_ADDR)     = 0xffffffffu;
  NEND_MMIO(NEND_MTIMECMP_ADDR + 4) = 0xffffffffu;
}

// Arm timer `cycles` from now. Keep high word max while updating low word to prevent glitches.
static void timer_in(uint32_t cycles) {
  uint32_t now = NEND_MMIO(NEND_MTIME_ADDR);
  NEND_MMIO(NEND_MTIMECMP_ADDR + 4) = 0xffffffffu;
  NEND_MMIO(NEND_MTIMECMP_ADDR)     = now + cycles;
  NEND_MMIO(NEND_MTIMECMP_ADDR + 4) = 0;
}

// Direct-mode handler: records trap context, clears interrupt sources, skips faulting instructions.
__attribute__((interrupt("machine"), aligned(64))) void trap_handler(void) {
  uint32_t cause = csr_read(mcause);
  last_cause = cause;
  last_tval  = csr_read(mtval);
  last_epc   = csr_read(mepc);
  trap_count++;

  if (cause == (INTERRUPT | 3))       NEND_MMIO(NEND_IRQ_SOFT_ADDR) = 0;
  else if (cause == (INTERRUPT | 7))  timer_off();
  else if (cause == (INTERRUPT | 11)) NEND_MMIO(NEND_IRQ_EXT_ADDR) = 0;
  else                                csr_write(mepc, last_epc + 4);
}

// Vectored mode: timer interrupt (BASE + 4 * 7) lands here.
__attribute__((interrupt("machine"))) void timer_vector(void) {
  vectored_hits++;
  timer_off();
}

// 64-byte aligned vector table: one 4-byte jump per cause; exceptions & MEI/MSI go to trap_handler.
__asm__(
    "  .text\n"
    "  .balign 64\n"
    "vector_table:\n"
    "  .rept 7\n"
    "  j trap_handler\n"
    "  .endr\n"
    "  j timer_vector\n"  // offset 4 * 7
    "  .rept 8\n"
    "  j trap_handler\n"
    "  .endr\n");
extern char vector_table[];

static void fail(int id, uint32_t got, uint32_t want) {
  puts("FAIL");
  putchar('#'); print_dec(id);
  puts("");
  puts("got / want:");   print_hex(got); putchar(' '); print_hex(want); puts("");
  puts("count cause tval epc:");
  print_dec(trap_count); putchar(' ');
  print_hex(last_cause); putchar(' ');
  print_hex(last_tval);  putchar(' ');
  print_hex(last_epc);   puts("");
  exit(id);
}

static void check(int id, uint32_t got, uint32_t want) {
  if (got != want) fail(id, got, want);
}

static void expect_trap(int id, uint32_t cause, uint32_t tval) {
  expected_count++;
  check(id, trap_count, expected_count);
  check(id, last_cause, cause);
  check(id, last_tval,  tval);
}

static void wait_for_trap(int id) {
  for (uint32_t i = 0; i < 1000 && trap_count == expected_count; i++) {}
  if (trap_count == expected_count) fail(id, trap_count, expected_count + 1);
}

int main(void) {
  uint32_t addr, target, ebreak_pc;

  // CSR basics & FENCE (no traps yet)
  csr_write(mtvec, (uint32_t)&trap_handler);
  check(1, csr_read(mtvec), (uint32_t)&trap_handler);
  csr_write(mscratch, 0x12345678u);
  check(2, csr_read(mscratch), 0x12345678u);
  csr_set(mscratch, 0x80000001u);
  csr_clear(mscratch, 0x00000008u);
  check(3, csr_read(mscratch), 0x92345671u);
  check(4, csr_read(misa), 0x40000100u);
  check(5, csr_read(mhartid), 0);
  check(6, csr_read(mstatus) & ~0x88u, 0x1800u);  // MPP hardwired to 2'b11
  uint32_t i0 = csr_read(minstret), c0 = csr_read(mcycle);
  __asm__ volatile("fence iorw, iorw");
  uint32_t i1 = csr_read(minstret), c1 = csr_read(mcycle);
  check(7, i1 - i0 > 0 && i1 - i0 < 10, 1);
  check(8, c1 - c0 > 0 && c1 - c0 < 20, 1);
  check(9, trap_count, 0);

  // Synchronous exceptions
  __asm__ volatile("ecall");
  expect_trap(10, 11, 0);

  // NEND latches mtval = pc_curr on EBREAK
  __asm__ volatile(
      "la %0, 1f\n"
      "1: ebreak\n"
      : "=r"(ebreak_pc));
  expect_trap(11, 3, ebreak_pc);

  __asm__ volatile(".word 0xffffffff");
  expect_trap(12, 2, 0xffffffffu);
  __asm__ volatile("csrr t0, 0x7c0" ::: "t0");    // nonexistent CSR
  expect_trap(13, 2, 0x7c0022f3u);
  __asm__ volatile("csrw mhartid, zero");         // write to read-only CSR
  expect_trap(14, 2, 0xf1401073u);
  __asm__ volatile("csrr t0, mhartid" ::: "t0");  // reading RO CSR is legal
  check(15, trap_count, expected_count);

  // Misaligned loads & stores
  addr = (uint32_t)&buf[0];
  buf[0] = 0x11111111u;
  buf[1] = 0x22222222u;
  __asm__ volatile("lw t0, 2(%0)" :: "r"(addr) : "t0");
  expect_trap(16, 4, addr + 2);
  __asm__ volatile("lh t0, 1(%0)" :: "r"(addr) : "t0");
  expect_trap(17, 4, addr + 1);
  __asm__ volatile("lh t0, 2(%0)" :: "r"(addr) : "t0");  // aligned halfword: no trap
  check(18, trap_count, expected_count);
  __asm__ volatile("sw zero, 1(%0)" :: "r"(addr) : "memory");
  expect_trap(19, 6, addr + 1);
  __asm__ volatile("sh zero, 3(%0)" :: "r"(addr) : "memory");
  expect_trap(20, 6, addr + 3);
  check(21, buf[0], 0x11111111u);  // suppressed stores wrote nothing
  check(22, buf[1], 0x22222222u);

  // Misaligned instruction target (JALR)
  __asm__ volatile(
      "la %0, 1f + 2\n"
      "jr %0\n"
      "1: nop\n"
      : "=&r"(target));
  expect_trap(23, 0, target);

  // Machine Timer Interrupt (MTI)
  csr_set(mie, MIE_MTIE);
  timer_in(100);
  csr_set(mstatus, MSTATUS_MIE);
  wait_for_trap(24);
  expect_trap(25, INTERRUPT | 7, 0);
  check(26, csr_read(mstatus) & MSTATUS_MIE, MSTATUS_MIE);  // MRET restored MIE

  // Machine External Interrupt (MEI)
  csr_set(mie, MIE_MEIE);
  NEND_MMIO(NEND_IRQ_EXT_ADDR) = 1;
  wait_for_trap(27);
  expect_trap(28, INTERRUPT | 11, 0);
  check(29, NEND_MMIO(NEND_IRQ_EXT_ADDR), 0);

  // Machine Software Interrupt (MSI)
  csr_set(mie, MIE_MSIE);
  NEND_MMIO(NEND_IRQ_SOFT_ADDR) = 1;
  wait_for_trap(30);
  expect_trap(31, INTERRUPT | 3, 0);
  check(32, NEND_MMIO(NEND_IRQ_SOFT_ADDR), 0);

  // Masked Timer IRQ with MIE clear: mip.MTIP sets, but no trap fires
  csr_clear(mstatus, MSTATUS_MIE);
  timer_in(50);
  for (uint32_t i = 0; i < 100 && !(csr_read(mip) & MIE_MTIE); i++) {}
  check(33, csr_read(mip) & MIE_MTIE, MIE_MTIE);
  check(34, trap_count, expected_count);
  timer_off();
  check(35, csr_read(mip) & MIE_MTIE, 0);

  // Vectored mode: timer goes to BASE + 4 * 7, synchronous ECALL still goes to BASE
  csr_write(mtvec, (uint32_t)vector_table | 1);
  check(36, csr_read(mtvec), (uint32_t)vector_table | 1);
  timer_in(100);
  csr_set(mstatus, MSTATUS_MIE);
  for (uint32_t i = 0; i < 1000 && !vectored_hits; i++) {}
  check(37, vectored_hits, 1);
  __asm__ volatile("ecall");
  expect_trap(38, 11, 0);

  puts("traps: all checks passed");
  return 0;
}