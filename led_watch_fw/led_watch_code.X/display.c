#include "mcc_generated_files/timer/tca0.h"
#include <util/atomic.h>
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

// Choose which LEDs are lit.
//   leds:  array of LED numbers (1..72); copied, so the caller need not keep it
//   count: how many LEDs are in the array; any beyond SLOTS are ignored
void display_set(const uint8_t *leds, uint8_t count) {
    // Interrupts off during the copy, so on_overflow() never sees a half-updated
    // list. Afterwards they return to their previous state (on or off).
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {

        // Always go through every slot: never writes past the end of list
        for (uint8_t i = 0; i < SLOTS; i++) {
            if(i < count) {
                list[i] = leds[i];          // slot used: copy the LED number
            } else {
                list[i] = 0;                // slot unused: 0 = dark, clears the old LED
            }
        }
    }
}


void display_init(void) {
    TCA0_Stop();
    TCA0_PeriodSet(7999);           // 2 ms at 4 MHz
    TCA0_OverflowCallbackRegister(on_overflow);
    TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;
    TCA0_Start();
}

