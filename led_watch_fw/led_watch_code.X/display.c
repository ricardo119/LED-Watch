#include "mcc_generated_files/timer/tca0.h"
#include "display.h"
#include "led.h"

#define SLOTS 4

static volatile uint8_t list[SLOTS] = {HOUR_LED(3), MINUTE_LED(0), MINUTE_LED(30)};

static void on_overflow(void) {             // runs every 2 ms
    static uint8_t slot = 0;

    led_on(list[slot]);
    slot++;
    if (slot >= SLOTS) slot = 0;
}


void display_init(void) {
    TCA0_Stop();
    TCA0_PeriodSet(7999);           // 2 ms at 4 MHz
    TCA0_OverflowCallbackRegister(on_overflow);
    TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;
    TCA0_Start();
}