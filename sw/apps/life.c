#include "zybo.h"

enum { LIFE_W = 40, LIFE_H = 30, LIFE_CELLS = LIFE_W * LIFE_H };

static uint8_t next_cells[LIFE_CELLS];
static volatile uint32_t step_requested;

void __attribute__((interrupt("machine"))) trap_handler(void)
{
    uint32_t cause = csr_read(mcause);

    if (cause == MCAUSE_IRQ_EXT) {
        ZYBO_IRQ_ACK = 1u;
        ++step_requested;
    }
}

/* Consume one queued button event without racing an interrupt update. */
static uint32_t consume_step_request(void)
{
    uint32_t pending;

    __asm__ volatile ("csrci mstatus, 8" ::: "memory");
    pending = step_requested;
    if (pending != 0u) {
        step_requested = pending - 1u;
    }
    __asm__ volatile ("csrsi mstatus, 8" ::: "memory");
    return pending != 0u;
}

static uint32_t cell_at(int x, int y)
{
    if ((x < 0) || (x >= LIFE_W) || (y < 0) || (y >= LIFE_H)) {
        return 0u;
    }
    return ZYBO_LIFE_CELL((uint32_t)(y * LIFE_W + x));
}

static void seed_board(void)
{
    int i;

    for (i = 0; i < LIFE_CELLS; ++i) {
        ZYBO_LIFE_CELL((uint32_t)i) = 0u;
    }

    /* Glider: moving pattern. */
    ZYBO_LIFE_CELL(2 * LIFE_W + 2) = 1u;
    ZYBO_LIFE_CELL(3 * LIFE_W + 3) = 1u;
    ZYBO_LIFE_CELL(4 * LIFE_W + 1) = 1u;
    ZYBO_LIFE_CELL(4 * LIFE_W + 2) = 1u;
    ZYBO_LIFE_CELL(4 * LIFE_W + 3) = 1u;

    /* Blinker: period-2 oscillator. */
    ZYBO_LIFE_CELL(10 * LIFE_W + 20) = 1u;
    ZYBO_LIFE_CELL(11 * LIFE_W + 20) = 1u;
    ZYBO_LIFE_CELL(12 * LIFE_W + 20) = 1u;

    /* Block: stable 2x2 still-life. */
    ZYBO_LIFE_CELL(20 * LIFE_W + 30) = 1u;
    ZYBO_LIFE_CELL(20 * LIFE_W + 31) = 1u;
    ZYBO_LIFE_CELL(21 * LIFE_W + 30) = 1u;
    ZYBO_LIFE_CELL(21 * LIFE_W + 31) = 1u;
}

static void advance_generation(void)
{
    int x;
    int y;
    int dx;
    int dy;
    int index;

    for (y = 0; y < LIFE_H; ++y) {
        for (x = 0; x < LIFE_W; ++x) {
            uint32_t neighbours = 0u;
            uint32_t alive = cell_at(x, y);

            for (dy = -1; dy <= 1; ++dy) {
                for (dx = -1; dx <= 1; ++dx) {
                    if ((dx != 0) || (dy != 0)) {
                        neighbours += cell_at(x + dx, y + dy);
                    }
                }
            }

            index = y * LIFE_W + x;
            next_cells[index] = (uint8_t)((neighbours == 3u) ||
                                ((alive != 0u) && (neighbours == 2u)));
        }
    }

    for (index = 0; index < LIFE_CELLS; ++index) {
        ZYBO_LIFE_CELL((uint32_t)index) = next_cells[index];
    }
}

static void show_generation(uint32_t generation)
{
    static const char prefix[] = "GAME OF LIFE GEN=";
    static const char digits[] = "0123456789ABCDEF";
    char line[32];
    uint32_t i;

    for (i = 0; i < sizeof(line); ++i) {
        line[i] = ' ';
    }
    for (i = 0; i < sizeof(prefix) - 1u; ++i) {
        line[i] = prefix[i];
    }
    for (i = 0; i < 8u; ++i) {
        line[sizeof(prefix) - 1u + i] = digits[(generation >> (28u - 4u * i)) & 0xFu];
    }
    zybo_video_text_write(line);
    ZYBO_VIDEO_VAL0 = generation;
}

int main(void)
{
    uint32_t generation = 0u;

    ZYBO_VIDEO_MODE = 0u;
    seed_board();
    show_generation(generation);
    interrupts_enable(trap_handler, MIE_MEIE);

    for (;;) {
        while (step_requested == 0u) {
            __asm__ volatile ("nop");
        }
        if (consume_step_request()) {
            advance_generation();
            ++generation;
            show_generation(generation);
        }
    }
}
