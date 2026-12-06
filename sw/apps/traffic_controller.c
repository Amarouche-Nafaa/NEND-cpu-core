#include "zybo.h"

// A deterministic, interrupt-driven traffic controller is a good match for a
// small RV32I MCU-style core: low latency, predictable state, and no OS.
enum { RED, AMBER, GREEN };
static volatile uint32_t tick;
static volatile uint32_t pedestrian_request;

void __attribute__((interrupt("machine"))) trap_handler(void) {
  uint32_t cause = csr_read(mcause);
  if (cause == MCAUSE_IRQ_TIMER) {
    ZYBO_MTIMECMP = ZYBO_MTIME + 12500000u; // 0.5 seconds
    tick = 1;
  } else if (cause == MCAUSE_IRQ_EXT) {
    ZYBO_IRQ_ACK = 1;
    pedestrian_request = 1;
  }
}

int main(void) {
  uint32_t state = GREEN, age = 0;
  ZYBO_VIDEO_MODE = 2;
  interrupts_enable(trap_handler);
  ZYBO_MTIMECMP = ZYBO_MTIME + 12500000u;
  ZYBO_VIDEO_VAL0 = state;
  for (;;) {
    if (!tick) continue;
    tick = 0;
    ++age;
    if (state == GREEN && (age >= 8 || (pedestrian_request && age >= 3))) {
      state = AMBER; age = 0;
    } else if (state == AMBER && age >= 2) {
      state = RED; age = 0; pedestrian_request = 0;
    } else if (state == RED && age >= 6) {
      state = GREEN; age = 0;
    }
    ZYBO_VIDEO_VAL0 = state;
    ZYBO_VIDEO_VAL1 = age;
    ZYBO_VIDEO_VAL2 = pedestrian_request;
  }
}
