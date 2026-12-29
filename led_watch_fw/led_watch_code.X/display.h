#ifndef DISPLAY_H
#define DISPLAY_H
#include <stdint.h>

void display_init(void);
void display_set(const uint8_t *leds, uint8_t count);
void display_brightness(uint16_t on_ticks);

#endif