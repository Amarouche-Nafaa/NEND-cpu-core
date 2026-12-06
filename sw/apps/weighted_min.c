#include "zybo.h"

/*
 * Two-variable integer linear program:
 *
 *   minimize       7*x + 11*y
 *   subject to    -2*x - y <= -16
 *                 -x - 2*y <= -18
 *                  x       <=  12
 *                        y <=  10
 *                 x,y are non-negative integers.
 *
 * The A matrix and b vector below are the explicit constraint data. The core
 * enumerates the small bounded integer domain and tests A*[x y]^T <= b.
 * The optimum is x=6, y=6, objective=108.
 */
static const int32_t A[6][2] = {
    { -2, -1 }, { -1, -2 }, { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 }
};
static const int32_t b[6] = { -16, -18, 12, 10, 0, 0 };
static const int32_t weights[2] = { 7, 11 };

static volatile uint32_t refresh_requested;

void __attribute__((interrupt("machine"))) trap_handler(void)
{
    uint32_t cause = csr_read(mcause);

    if (cause == MCAUSE_IRQ_TIMER) {
        zybo_mtimecmp_write(zybo_mtime_read() + 25000000ull);
        refresh_requested = 1u;
    } else if (cause == MCAUSE_IRQ_EXT) {
        ZYBO_IRQ_ACK = 1u;
        refresh_requested = 1u;
    }
}

static void put_two_digits(char *dst, uint32_t value)
{
    uint32_t tens = 0u;
    if (value > 99u) value = 99u;
    while (value >= 10u) {
        value -= 10u;
        ++tens;
    }
    dst[0] = (char)('0' + tens);
    dst[1] = (char)('0' + value);
}

static void put_three_digits(char *dst, uint32_t value)
{
    uint32_t hundreds = 0u;
    uint32_t tens = 0u;
    if (value > 999u) value = 999u;
    while (value >= 100u) {
        value -= 100u;
        ++hundreds;
    }
    while (value >= 10u) {
        value -= 10u;
        ++tens;
    }
    dst[0] = (char)('0' + hundreds);
    dst[1] = (char)('0' + tens);
    dst[2] = (char)('0' + value);
}
static void calculate_and_display(void)
{
    int32_t x;
    int32_t y;
    int32_t row;
    int32_t best_x = -1;
    int32_t best_y = -1;
    int32_t best_cost = 0x7FFFFFFF;
    int32_t cost;
    int feasible;
    char line[32] = "MIN 7X+11Y X=00 Y=00 COST=000";

    for (x = 0; x <= 12; ++x) {
        for (y = 0; y <= 10; ++y) {
            feasible = 1;
            for (row = 0; row < 6; ++row) {
                if ((A[row][0] * x + A[row][1] * y) > b[row]) {
                    feasible = 0;
                    break;
                }
            }

            if (feasible) {
                cost = weights[0] * x + weights[1] * y;
                if (cost < best_cost) {
                    best_cost = cost;
                    best_x = x;
                    best_y = y;
                }
            }
        }
    }

    if (best_x >= 0) {
        /* Bar heights are pre-scaled to pixels; raw values go in the text. */
        ZYBO_VIDEO_VAL0 = (uint32_t)best_x * 20u;
        ZYBO_VIDEO_VAL1 = (uint32_t)best_y * 20u;
        ZYBO_VIDEO_VAL2 = (uint32_t)best_cost * 2u;
        put_two_digits(&line[13], (uint32_t)best_x);
        put_two_digits(&line[18], (uint32_t)best_y);
        put_three_digits(&line[26], (uint32_t)best_cost);
    }
    zybo_video_text_write(line);
}

int main(void)
{
    ZYBO_VIDEO_MODE = 1u;
    zybo_mtimecmp_write(zybo_mtime_read() + 25000000ull);
    interrupts_enable(trap_handler, MIE_MTIE | MIE_MEIE);
    refresh_requested = 1u;

    for (;;) {
        if (refresh_requested != 0u) {
            refresh_requested = 0u;
            calculate_and_display();
        }
    }
}
