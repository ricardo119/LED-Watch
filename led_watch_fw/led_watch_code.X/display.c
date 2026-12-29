#include "mcc_generated_files\timer\tca0.h"
#include "display.h"
#include "led.h"

static void on_overflow(void) {
    static uint8_t ticks = 0;
    static bool on = false;

    if (++ticks >= 250) {
        ticks = 0;
        on = !on;
        if (on) led_on(1);
        else leds_off();
    }
}


void display_init(void) {
    TCA0_Stop();
    TCA0_PeriodSet(7999);           // 2 ms at 4 MHz
    TCA0_OverflowCallbackRegister(on_overflow);
    TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;
    TCA0_Start();
}