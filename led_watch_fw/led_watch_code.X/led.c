#include "led.h"
#include "mcc_generated_files/system/system.h"

typedef struct { PORT_t *port; uint8_t bm; } line_t;

static const line_t line[9] = {
    { &PORTA, PIN3_bm },    // L0
    { &PORTA, PIN4_bm },    // L1
    { &PORTA, PIN5_bm },    // L2
    { &PORTB, PIN2_bm },    // L3
    { &PORTB, PIN3_bm },    // L4
    { &PORTB, PIN4_bm },    // L5
    { &PORTB, PIN5_bm },    // L6
    { &PORTC, PIN0_bm },    // L7
    { &PORTC, PIN1_bm },    // L8
};

void leds_off(void) {

    for (uint8_t i = 0; i < 9; i++) {
        line[i].port->DIRCLR = line[i].bm;    // input = floating
        line[i].port->OUTCLR = line[i].bm;    // low
    }
}

void led_on(uint8_t n) {

    leds_off();

    if (n < 1 || n > 72) return;

    uint8_t row = (n - 1) / 8;
    uint8_t k = (n - 1) % 8;
    uint8_t col = (k < row) ? k : k + 1;

    line[col].port->OUTSET = line[col].bm;
    line[col].port->DIRSET = line[col].bm;
    line[row].port->DIRSET = line[row].bm;
}