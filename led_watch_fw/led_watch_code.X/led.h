#ifndef LED_H
#define LED_H
#include <stdint.h>

#define MINUTE_LED(m) ((uint8_t)(1 + ((m) % 60)))
#define HOUR_LED(h) ((uint8_t)(61 + ((h) % 12)))

void leds_off(void);
void led_on(uint8_t n);

#endif