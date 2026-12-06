#include "zybo.h"

/*
 * Educational closed-loop PI controller with a software thermal plant.
 *
 * The controller and plant use integer fixed-point arithmetic only.  The
 * firmware is intentionally RV32I + Zicsr compatible (no M/F extension).
 * A 1.25-million-cycle timer interval gives a 20 Hz sample rate at 25 MHz.
 * BTN1 changes the requested temperature between 60 C and 80 C.
 *
 * Display scaling: temperature, setpoint, and heater command are multiplied
 * by three before being written to the VGA bar-graph registers.
 */

#define TIMER_PERIOD_TICKS 1250000ull  /* 25 MHz / 20 Hz */
#define Q4_ONE             16
#define AMBIENT_Q4         (20 * Q4_ONE)
#define TEMP_MIN_Q4        0
#define TEMP_MAX_Q4        (150 * Q4_ONE)
#define INTEGRAL_LIMIT_Q4  (4096 * Q4_ONE)

static volatile uint32_t refresh_requested;
static volatile uint32_t setpoint_c;

static int32_t temperature_q4;
static int32_t integral_q4;
static uint32_t heater_percent;

void __attribute__((interrupt("machine"))) trap_handler(void)
{
    uint32_t cause = csr_read(mcause);

    if (cause == MCAUSE_IRQ_TIMER) {
        zybo_mtimecmp_write(zybo_mtime_read() + TIMER_PERIOD_TICKS);
        refresh_requested = 1u;
    } else if (cause == MCAUSE_IRQ_EXT) {
        ZYBO_IRQ_ACK = 1u;
        setpoint_c = (setpoint_c == 60u) ? 80u : 60u;
        refresh_requested = 1u;
    }
}

static uint32_t clamp_u32(uint32_t value, uint32_t maximum)
{
    return (value > maximum) ? maximum : value;
}

static void write_two_digits(char *dst, uint32_t value)
{
    uint32_t tens = 0u;
    value = clamp_u32(value, 99u);
    while (value >= 10u) {
        value -= 10u;
        ++tens;
    }
    dst[0] = (char)('0' + tens);
    dst[1] = (char)('0' + value);
}

static void write_three_digits(char *dst, uint32_t value)
{
    uint32_t hundreds = 0u;
    uint32_t tens = 0u;
    value = clamp_u32(value, 999u);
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

/* One discrete PI update and one simple first-order thermal-plant update. */
static void control_step(void)
{
    int32_t setpoint_q4 = (int32_t)setpoint_c * Q4_ONE;
    int32_t error_q4 = setpoint_q4 - temperature_q4;
    int32_t proportional;
    int32_t control;
    int32_t heat_loss;
    int32_t net_heat;

    integral_q4 += error_q4;
    if (integral_q4 > INTEGRAL_LIMIT_Q4)
        integral_q4 = INTEGRAL_LIMIT_Q4;
    else if (integral_q4 < -INTEGRAL_LIMIT_Q4)
        integral_q4 = -INTEGRAL_LIMIT_Q4;

    /* Kp = 3/16 and Ki = 1/1024 in the chosen fixed-point scaling. */
    proportional = (error_q4 * 3) >> 4;
    control = proportional + (integral_q4 >> 10);
    if (control < 0)
        control = 0;
    else if (control > 100)
        control = 100;
    heater_percent = (uint32_t)control;

    /*
     * The plant loses heat to a 20 C ambient.  The right shifts model a small
     * thermal time constant at 20 Hz without requiring division hardware.
     */
    heat_loss = (temperature_q4 - AMBIENT_Q4) >> 3;
    if (heat_loss < 0)
        heat_loss = 0;
    net_heat = (int32_t)heater_percent - heat_loss;
    temperature_q4 += net_heat >> 5;

    if (temperature_q4 < TEMP_MIN_Q4)
        temperature_q4 = TEMP_MIN_Q4;
    else if (temperature_q4 > TEMP_MAX_Q4)
        temperature_q4 = TEMP_MAX_Q4;
}

static void update_display(void)
{
    char line[32] = "PI TEMP=25C SET=60C OUT=000%";
    uint32_t temperature_c = (uint32_t)((temperature_q4 + 8) >> 4);
    uint32_t target_c = setpoint_c;

    write_two_digits(&line[8], temperature_c);
    write_two_digits(&line[16], target_c);
    write_three_digits(&line[24], heater_percent);

    ZYBO_VIDEO_VAL0 = temperature_c * 3u;
    ZYBO_VIDEO_VAL1 = target_c * 3u;
    ZYBO_VIDEO_VAL2 = heater_percent * 3u;
    zybo_video_text_write(line);
}

int main(void)
{
    ZYBO_VIDEO_MODE = 2u;

    temperature_q4 = 25 * Q4_ONE;
    integral_q4 = 0;
    heater_percent = 0u;
    setpoint_c = 60u;
    refresh_requested = 0u;

    /* Publish the deterministic initial condition before enabling IRQs. */
    update_display();

    zybo_mtimecmp_write(zybo_mtime_read() + TIMER_PERIOD_TICKS);
    interrupts_enable(trap_handler, MIE_MTIE | MIE_MEIE);

    for (;;) {
        if (refresh_requested != 0u) {
            refresh_requested = 0u;
            control_step();
            update_display();
        }
    }
}
