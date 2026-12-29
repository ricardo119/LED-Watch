#include "mcc_generated_files/timer/tca0.h"
#include <util/atomic.h>
#include "display.h"
#include "led.h"

#define TICKS_PER_PERCENT 80                // one slot = 8000 ticks = 100%
#define SLOTS 4

static volatile uint8_t list[SLOTS];        // LEDs to show, 0 = dark; filled by display_set()

static void on_compare(void) {              // runs on_ticks after each overflow
    leds_off();
}

static void on_overflow(void) {             // runs every 2 ms
    static uint8_t slot = 0;

    led_on(list[slot]);
    slot++;
    if (slot >= SLOTS) slot = 0;
}

void display_brightness(uint8_t percent) {
    if (percent > 100) percent = 100;
    TCA0_Compare0BufferSet((uint16_t)percent * TICKS_PER_PERCENT);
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
    TCA0_Compare0Set(2000);          // strating on-time: 0.5 ms
    TCA0_OverflowCallbackRegister(on_overflow);
    TCA0_Compare0CallbackRegister(on_compare);
    TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm | TCA_SINGLE_CMP0_bm;
    TCA0_Start();
}

