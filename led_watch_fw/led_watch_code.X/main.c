/*
 * LED Watch - board FW
 * MCU: ATtiny1616 (VQFN-20), programmed over UPDI with an MPLAB Snap
 * Toolchain: MPLAB X IDE + XC8 (AVR)
 *
 * What it does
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


#include "mcc_generated_files/system/system.h"          // Includes all the MCC generated drivers and files necessary for the run of the MCU
#include <util/delay.h>                                 // _delay_ms(); keep after system.h, which defines F_CPU
#include "led.h"
#include "display.h"

volatile uint8_t dbg_led;
int main(void)
{

    SYSTEM_Initialize();                                // Sets up clock, PINs, ADC0, I2C, VREF and interrupts
    display_init(); 
    
    uint8_t m = 0;

    uint8_t leds[3] = { HOUR_LED(3), MINUTE_LED(30), MINUTE_LED(m) };
    display_set(leds, 3);

   while (1) {
        display_brightness(5);
        _delay_ms(1000);
        display_brightness(25);
        _delay_ms(1000);
        display_brightness(100);
        _delay_ms(1000);
    }
}