/*
 * LED Watch - board self-test firmware
 * MCU: ATtiny1616 (VQFN-20), programmed over UPDI with an MPLAB Snap
 * Toolchain: MPLAB X IDE + XC8 (AVR)
 *
 * What it does
 *   1. LED sweep   : lights all 72 LEDs one by one (12 o'clock clockwise,
 *                    first the 60 minute LEDs, then the 12 hour LEDs).
 *   2. Status      : for about 3 s shows the I2C results on the hour ring
 *                      12 o'clock hour LED = RTC (RV-3028) answers
 *                       3 o'clock hour LED = accelerometer answers (WHO_AM_I = 0x33)
 *                    steady = OK, blinking = FAIL
 *   3. Clock mode  : shows the time running in the RTC
 *                      hour LED   = hours (12 h)
 *                      minute LED = minutes
 *                      a second dot moving around the minute ring
 *   3b. Dimming demo: 4 hour LEDs (12, 3, 6, 9) step through the 8
 *        brightness levels, dim -> bright -> dim, twice
 *   4. The modes then repeat by themselves (no buttons needed):
 *        clock 30 s (AUTO-DIMMED by the light sensor) -> tilt 10 s
 *        -> light 10 s -> clock ...
 *      Before each mode its marker hour LED flashes 3 times:
 *        12 o'clock = clock, 6 o'clock = tilt, 9 o'clock = light
 *      Tilt  : one minute LED points "down" (all hour LEDs when lying flat)
 *      Light : a bar on the minute ring shows the light level
 *
 * Hardware (from led_watch.kicad_sch)
 *   LED lines L0..L8 = PA3 PA4 PA5 PB2 PB3 PB4 PB5 PC0 PC1
 *     LED Dn (n = 1..72): i = n-1, row = i/8, k = i%8, col = (k < row) ? k : k+1
 *     anode   = line[col]  (direct)
 *     cathode = line[row]  (through its 270R resistor)
 *     D1..D60 = minutes 0..59, D61..D72 = hours 12,1..11
 *   I2C (TWI0): PB0 = SCL, PB1 = SDA
 *     RV-3028-C7 RTC at 0x52, LIS2DH12 / LIS2DE12 accelerometer at 0x18
 *   Light sensor ALS-PT19: power PA1, output PA7 (AIN7), 47k to GND
 *   Buttons: SW1 PC2, SW2 PC3 to GND (internal pull-ups)
 */

#define F_CPU 3333333UL      /* default clock: 20 MHz / 6 */

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* ------------------------------------------------------------------ */
/* LED charlieplex                                                    */
/* ------------------------------------------------------------------ */

typedef struct {
    PORT_t *port;
    uint8_t bm;
} line_t;

static const line_t line[9] = {
    { &PORTA, PIN3_bm },  /* L0 PA3 */
    { &PORTA, PIN4_bm },  /* L1 PA4 */
    { &PORTA, PIN5_bm },  /* L2 PA5 */
    { &PORTB, PIN2_bm },  /* L3 PB2 */
    { &PORTB, PIN3_bm },  /* L4 PB3 */
    { &PORTB, PIN4_bm },  /* L5 PB4 */
    { &PORTB, PIN5_bm },  /* L6 PB5 */
    { &PORTC, PIN0_bm },  /* L7 PC0 */
    { &PORTC, PIN1_bm },  /* L8 PC1 */
};

#define LED_A_MASK (PIN3_bm | PIN4_bm | PIN5_bm)
#define LED_B_MASK (PIN2_bm | PIN3_bm | PIN4_bm | PIN5_bm)
#define LED_C_MASK (PIN0_bm | PIN1_bm)

#define MINUTE_LED(m) ((uint8_t)(1 + ((m) % 60)))  /* m = 0..59 */
#define HOUR_LED(h)   ((uint8_t)(61 + ((h) % 12))) /* h = 0..11, 0 = 12 o'clock */

static void leds_off(void)
{
    /* all LED lines to high impedance (inputs, no pull-up) */
    PORTA.DIRCLR = LED_A_MASK;
    PORTB.DIRCLR = LED_B_MASK;
    PORTC.DIRCLR = LED_C_MASK;
    PORTA.OUTCLR = LED_A_MASK;
    PORTB.OUTCLR = LED_B_MASK;
    PORTC.OUTCLR = LED_C_MASK;
}

/* light LED Dn, n = 1..72 */
static void led_on(uint8_t n)
{
    leds_off();
    if (n < 1 || n > 72) return;

    uint8_t i   = n - 1;
    uint8_t row = i / 8;
    uint8_t k   = i % 8;
    uint8_t col = (k < row) ? k : (uint8_t)(k + 1);

    const line_t *a = &line[col];   /* anode   */
    const line_t *c = &line[row];   /* cathode */

    a->port->OUTSET = a->bm;
    c->port->OUTCLR = c->bm;
    a->port->DIRSET = a->bm;
    c->port->DIRSET = c->bm;
}

/* show a set of LEDs for about 'ms' milliseconds (multiplexed) */
static void show(const uint8_t *list, uint8_t count, uint16_t ms)
{
    if (count == 0) {
        leds_off();
        while (ms--) _delay_ms(1);
        return;
    }
    uint32_t total_us = (uint32_t)ms * 1000UL;
    uint32_t t = 0;
    while (t < total_us) {
        for (uint8_t j = 0; j < count; j++) {
            led_on(list[j]);
            _delay_us(250);
            t += 250;
        }
    }
    leds_off();
}

/* ------------------------------------------------------------------ */
/* Dimming                                                            */
/*   A frame lasts FRAME_US. Each lit LED is on for on_us once per     */
/*   frame, then everything is off until the frame ends.               */
/*   brightness = on_us / FRAME_US, the same however many LEDs are lit */
/* ------------------------------------------------------------------ */

#define FRAME_US   10000U          /* 10 ms frame = 100 Hz refresh */
#define DIM_LEVELS 8

/* on-time per LED per frame in us, roughly logarithmic (eye response) */
static const uint16_t dim_on_us[DIM_LEVELS] = {
    20, 40, 80, 150, 300, 600, 1200, 2500
};

/* busy-wait a variable number of microseconds (10 us resolution) */
static void wait_us(uint16_t us)
{
    while (us >= 10) {
        _delay_us(9);              /* ~1 us of loop overhead at 3.3 MHz */
        us -= 10;
    }
}

/* show LEDs at a brightness level for about 'ms' milliseconds */
static void show_dim(const uint8_t *list, uint8_t count, uint16_t ms, uint8_t level)
{
    if (level >= DIM_LEVELS) level = DIM_LEVELS - 1;
    uint16_t on = dim_on_us[level];
    uint16_t frames = ms / (FRAME_US / 1000U);
    if (frames == 0) frames = 1;

    while (frames--) {
        uint16_t used = 0;
        for (uint8_t j = 0; j < count; j++) {
            led_on(list[j]);
            wait_us(on);
            used += on;
        }
        leds_off();
        if (used < FRAME_US) wait_us(FRAME_US - used);
    }
}

/* ------------------------------------------------------------------ */
/* I2C master (TWI0, polling, with timeouts)                          */
/* ------------------------------------------------------------------ */

#define RTC_ADDR 0x52
#define ACC_ADDR 0x18

static void twi_init(void)
{
    /* 100 kHz: BAUD = F_CPU / (2 * F_SCL) - 5 */
    TWI0.MBAUD   = (uint8_t)(F_CPU / (2UL * 100000UL) - 5);
    TWI0.MCTRLA  = TWI_ENABLE_bm;
    TWI0.MSTATUS = TWI_BUSSTATE_IDLE_gc;
}

static bool twi_wait(uint8_t flags)
{
    uint16_t timeout = 20000;
    while (!(TWI0.MSTATUS & flags)) {
        if (--timeout == 0) return false;
    }
    if (TWI0.MSTATUS & (TWI_ARBLOST_bm | TWI_BUSERR_bm)) return false;
    return true;
}

static void twi_stop(void)
{
    TWI0.MCTRLB = TWI_MCMD_STOP_gc;
}

static void twi_recover(void)
{
    TWI0.MCTRLA  = 0;
    TWI0.MSTATUS = TWI_ARBLOST_bm | TWI_BUSERR_bm | TWI_RIF_bm | TWI_WIF_bm;
    twi_init();
}

/* write 'n' bytes to register 'reg' */
static bool i2c_write(uint8_t addr, uint8_t reg, const uint8_t *data, uint8_t n)
{
    TWI0.MADDR = (uint8_t)(addr << 1);
    if (!twi_wait(TWI_WIF_bm) || (TWI0.MSTATUS & TWI_RXACK_bm)) goto fail;

    TWI0.MDATA = reg;
    if (!twi_wait(TWI_WIF_bm) || (TWI0.MSTATUS & TWI_RXACK_bm)) goto fail;

    for (uint8_t j = 0; j < n; j++) {
        TWI0.MDATA = data[j];
        if (!twi_wait(TWI_WIF_bm) || (TWI0.MSTATUS & TWI_RXACK_bm)) goto fail;
    }
    twi_stop();
    return true;

fail:
    twi_stop();
    twi_recover();
    return false;
}

/* read 'n' bytes starting at register 'reg' */
static bool i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, uint8_t n)
{
    if (n == 0) return true;

    TWI0.MADDR = (uint8_t)(addr << 1);
    if (!twi_wait(TWI_WIF_bm) || (TWI0.MSTATUS & TWI_RXACK_bm)) goto fail;

    TWI0.MDATA = reg;
    if (!twi_wait(TWI_WIF_bm) || (TWI0.MSTATUS & TWI_RXACK_bm)) goto fail;

    TWI0.MADDR = (uint8_t)((addr << 1) | 1);   /* repeated start, read */
    for (uint8_t j = 0; j < n; j++) {
        if (!twi_wait(TWI_RIF_bm)) goto fail;
        data[j] = TWI0.MDATA;
        if (j + 1 < n) {
            TWI0.MCTRLB = TWI_MCMD_RECVTRANS_gc;          /* ACK, next byte */
        } else {
            TWI0.MCTRLB = TWI_ACKACT_bm | TWI_MCMD_STOP_gc; /* NACK + STOP */
        }
    }
    return true;

fail:
    twi_stop();
    twi_recover();
    return false;
}

static uint8_t bcd2bin(uint8_t v)
{
    return (uint8_t)((v >> 4) * 10 + (v & 0x0F));
}

/* ------------------------------------------------------------------ */
/* Light sensor (ADC0 on AIN7)                                        */
/* ------------------------------------------------------------------ */

static void adc_init(void)
{
    PORTA.DIRSET    = PIN1_bm;                    /* PA1 = sensor power */
    PORTA.OUTCLR    = PIN1_bm;
    PORTA.PIN7CTRL  = PORT_ISC_INPUT_DISABLE_gc;  /* PA7 analog only */

    VREF.CTRLA   = VREF_ADC0REFSEL_1V1_gc;        /* 1.1 V reference */
    ADC0.CTRLC   = ADC_SAMPCAP_bm | ADC_REFSEL_INTREF_gc | ADC_PRESC_DIV16_gc;
    ADC0.MUXPOS  = ADC_MUXPOS_AIN7_gc;
    ADC0.CTRLA   = ADC_ENABLE_bm;                 /* 10-bit */
}

static uint16_t light_read(void)
{
    leds_off();                    /* don't measure our own LEDs */
    PORTA.OUTSET = PIN1_bm;        /* power the sensor */
    _delay_ms(2);
    ADC0.COMMAND = ADC_STCONV_bm;
    while (ADC0.COMMAND & ADC_STCONV_bm) { }
    uint16_t v = ADC0.RES;
    PORTA.OUTCLR = PIN1_bm;        /* power off */
    return v;                      /* 0..1023 */
}

/* ------------------------------------------------------------------ */
/* Buttons                                                            */
/* ------------------------------------------------------------------ */

static void buttons_init(void)
{
    PORTC.DIRCLR   = PIN2_bm | PIN3_bm;
    PORTC.PIN2CTRL = PORT_PULLUPEN_bm;
    PORTC.PIN3CTRL = PORT_PULLUPEN_bm;
}

/* Buttons are not used in this version (switches can't be pressed).
   The pins are kept as inputs with pull-ups so they don't float.     */

/* ------------------------------------------------------------------ */
/* Self-test steps                                                    */
/* ------------------------------------------------------------------ */

static void led_sweep(void)
{
    for (uint8_t n = 1; n <= 72; n++) {
        led_on(n);
        _delay_ms(40);
    }
    leds_off();
    _delay_ms(300);
}

static void show_status(bool rtc_ok, bool acc_ok)
{
    /* 12 o'clock hour LED = RTC, 3 o'clock hour LED = accelerometer
       steady = OK, blinking = FAIL                                    */
    for (uint8_t t = 0; t < 12; t++) {        /* 12 x 250 ms = 3 s */
        bool blink_on = (t & 1) == 0;
        uint8_t list[2];
        uint8_t cnt = 0;
        if (rtc_ok || blink_on) list[cnt++] = HOUR_LED(0);
        if (acc_ok || blink_on) list[cnt++] = HOUR_LED(3);
        show(list, cnt, 250);
    }
}

/* ------------------------------------------------------------------ */
/* Modes                                                              */
/* ------------------------------------------------------------------ */

static void mode_tilt(void)
{
    uint8_t who = 0;
    if (!i2c_read(ACC_ADDR, 0x0F, &who, 1) || who != 0x33) {
        uint8_t l = HOUR_LED(3);       /* blink 3 o'clock = accel fail */
        show(&l, 1, 150);
        show(&l, 0, 150);
        return;
    }
    uint8_t xh = 0, yh = 0;
    i2c_read(ACC_ADDR, 0x29, &xh, 1);   /* OUT_X_H */
    i2c_read(ACC_ADDR, 0x2B, &yh, 1);   /* OUT_Y_H */
    int8_t x = (int8_t)xh;
    int8_t y = (int8_t)yh;

    if ((x > -4 && x < 4) && (y > -4 && y < 4)) {
        /* lying flat: light all hour LEDs */
        uint8_t list[12];
        for (uint8_t h = 0; h < 12; h++) list[h] = HOUR_LED(h);
        show(list, 12, 60);
        return;
    }
    float a = atan2f((float)x, (float)-y);          /* -pi..pi */
    int16_t idx = (int16_t)((a + (float)M_PI) * 60.0f / (2.0f * (float)M_PI));
    if (idx >= 60) idx = 0;
    uint8_t l = MINUTE_LED(idx);
    show(&l, 1, 60);
}

static void mode_light(void)
{
    uint16_t v = light_read();
    uint8_t n = (uint8_t)(((uint32_t)v * 60UL) / 1024UL);
    if (n == 0) n = 1;
    uint8_t list[60];
    for (uint8_t m = 0; m < n; m++) list[m] = MINUTE_LED(m);
    show(list, n, 80);
}

/* ------------------------------------------------------------------ */
/* Automatic brightness from the light sensor                         */
/* ------------------------------------------------------------------ */

/* ADC reading needed to reach level 1..7 (10-bit, 1.1 V ref, 47k).
   Doubling steps because the eye works on a log scale. Tune these
   after watching the light mode bar in your rooms.                   */
static const uint16_t dim_thr[DIM_LEVELS - 1] = {
    4, 8, 16, 32, 64, 128, 256
};

static uint16_t light_avg   = 0;   /* smoothed reading */
static uint8_t  light_level = 4;   /* current brightness level */

static void light_update(void)
{
    uint16_t v = light_read();

    /* smoothing: avg = 3/4 old + 1/4 new */
    if (light_avg == 0) light_avg = v;
    else light_avg = (uint16_t)((light_avg * 3U + v) / 4U);

    /* hysteresis: go up only 25 % above a threshold,
       go down only 25 % below it                                     */
    while (light_level < DIM_LEVELS - 1 &&
           light_avg >= dim_thr[light_level] + dim_thr[light_level] / 4U)
        light_level++;
    while (light_level > 0 &&
           light_avg < dim_thr[light_level - 1] - dim_thr[light_level - 1] / 4U)
        light_level--;
}

/* clock face with automatic brightness, one call = ~100 ms */
static void mode_clock_dim(void)
{
    static uint8_t calls = 0;
    if (calls == 0) light_update();          /* read sensor every ~2 s */
    if (++calls >= 20) calls = 0;

    uint8_t t[3];
    if (!i2c_read(RTC_ADDR, 0x00, t, 3)) {
        uint8_t l = HOUR_LED(0);
        show(&l, 1, 150);
        show(&l, 0, 150);
        return;
    }
    uint8_t sec  = bcd2bin(t[0] & 0x7F);
    uint8_t min  = bcd2bin(t[1] & 0x7F);
    uint8_t hour = bcd2bin(t[2] & 0x3F);

    uint8_t list[3];
    uint8_t cnt = 0;
    list[cnt++] = HOUR_LED(hour % 12);
    list[cnt++] = MINUTE_LED(min);
    if (sec != min) list[cnt++] = MINUTE_LED(sec);
    show_dim(list, cnt, 100, light_level);
}

/* steps 4 hour LEDs through every brightness level, up and down */
static void dim_demo(void)
{
    const uint8_t list[4] = { HOUR_LED(0), HOUR_LED(3), HOUR_LED(6), HOUR_LED(9) };
    for (uint8_t r = 0; r < 2; r++) {
        for (uint8_t lv = 0; lv < DIM_LEVELS; lv++)
            show_dim(list, 4, 700, lv);
        for (uint8_t lv = DIM_LEVELS - 1; lv > 0; lv--)
            show_dim(list, 4, 700, (uint8_t)(lv - 1));
    }
    leds_off();
    _delay_ms(500);
}

/* ------------------------------------------------------------------ */
/* Automatic mode cycling                                             */
/* ------------------------------------------------------------------ */

#define MODE_TIME_MS 10000UL    /* how long tilt and light run */

static void mode_marker(uint8_t hour)
{
    uint8_t l = HOUR_LED(hour);
    for (uint8_t i = 0; i < 3; i++) {
        show(&l, 1, 150);
        show(&l, 0, 150);
    }
}

/* runs fn() repeatedly for about MODE_TIME_MS; call_ms = time of one call */
static void run_mode(void (*fn)(void), uint16_t call_ms, uint32_t time_ms)
{
    uint16_t calls = (uint16_t)(time_ms / call_ms);
    while (calls--) fn();
}

/* ------------------------------------------------------------------ */

int main(void)
{
    leds_off();
    buttons_init();
    adc_init();
    twi_init();
    _delay_ms(50);   /* let the RTC and accelerometer start */

    /* 1. every LED once */
    led_sweep();

    /* 2. I2C devices */
    uint8_t tmp = 0;
    bool rtc_ok = i2c_read(RTC_ADDR, 0x00, &tmp, 1);

    uint8_t who = 0;
    bool acc_ok = i2c_read(ACC_ADDR, 0x0F, &who, 1) && (who == 0x33);
    if (acc_ok) {
        uint8_t ctrl1 = 0x57;   /* CTRL_REG1: 100 Hz, X/Y/Z enabled */
        i2c_write(ACC_ADDR, 0x20, &ctrl1, 1);
    }

    show_status(rtc_ok, acc_ok);

    /* 3b. dimming demo */
    dim_demo();

    /* 3. run */
    while (1) {
        mode_marker(0);              /* 12 o'clock: clock */
        run_mode(mode_clock_dim, 100, 30000UL);   /* 30 s auto-dim */

        mode_marker(6);              /*  6 o'clock: tilt  */
        run_mode(mode_tilt, 60, MODE_TIME_MS);

        mode_marker(9);              /*  9 o'clock: light */
        run_mode(mode_light, 80, MODE_TIME_MS);
    }
}