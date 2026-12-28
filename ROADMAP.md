# Firmware roadmap

Build plan for the LED Watch firmware (ATtiny1616, XC8, MCC drivers). Each step adds one
piece of hardware or one feature and ends with a test on the real board. Finish the test
before starting the next step.

## Hardware summary

| Part | Function | Connection |
|---|---|---|
| U3 ATtiny1616 | MCU, 4 MHz, 16 KB flash, 2 KB RAM | Programmed over UPDI (PA0) with MPLAB Snap |
| D1-D60 | Minute ring, clockwise from 12 o'clock | Charlieplexed on 9 lines |
| D61-D72 | Hour ring, clockwise from 12 o'clock | Same 9 lines |
| U1 RV-3028-C7 | Real-time clock | I2C `0x52`, interrupt on PA2 (100k pull-up) |
| U2 LIS2DE12 | Accelerometer | I2C `0x18`, INT1 on PA6 |
| LED1 ALS-PT19 | Light sensor | Power from PA1, output on PA7 (AIN7), 47k to GND |
| SW1, SW2 | Buttons to GND | PC2, PC3 (internal pull-ups) |
| BT1 | CR2032 coin cell | Powers everything directly, no regulator |

I2C: SCL = PB0, SDA = PB1, 10k pull-ups.

### LED wiring

| Line | L0 | L1 | L2 | L3 | L4 | L5 | L6 | L7 | L8 |
|---|---|---|---|---|---|---|---|---|---|
| Pin | PA3 | PA4 | PA5 | PB2 | PB3 | PB4 | PB5 | PC0 | PC1 |

For LED `Dn` (n = 1 to 72):

```c
i   = n - 1;
row = i / 8;                       // cathode line, through its 270R resistor
k   = i % 8;
col = (k < row) ? k : k + 1;       // anode line
```

To light one LED, drive `col` high and `row` low, and leave the other seven lines as inputs.

## Overview

| Step | Goal | Milestone |
|---|---|---|
| 0 | Build, program and run | |
| 1 | Light every LED, one at a time | |
| 2 | Show several LEDs together | Display works |
| 3 | Talk to both I2C chips | |
| 4 | Read and set the time | |
| 5 | Clock face | **v0.1: it tells the time** |
| 6 | Automatic brightness | |
| 7 | Sleep and low power | **v0.2: it runs from the coin cell** |
| 8 | Wake on motion | **v0.3: it works as a watch** |
| 9 | User input and settings | |
| 10 | Final testing | **v1.0** |

## Steps

### Step 0: Toolchain

- [ ] The project builds in VS Code
- [ ] The Snap finds the chip and programs it
- [ ] `SYSTEM_Initialize()` runs and one LED lights

**Test:** D1 (12 o'clock, minute ring) is on.

### Step 1: LED driver

New files: `leds.c`, `leds.h`

- [ ] Table of the 9 lines (port and pin mask)
- [ ] `leds_off()`: set all 9 lines as inputs
- [ ] `led_on(n)`: light LED `n` using the formula above
- [ ] Helpers `MINUTE_LED(m)` and `HOUR_LED(h)`
- [ ] Sweep from D1 to D72

**Test:** exactly one LED is lit at a time, clockwise around the minute ring and then the
hour ring. Write down any LED that is dark or out of order.

### Step 2: Display multiplexing

Only one LED is lit at any instant. Switching quickly between them makes several look lit.

- [ ] Add a timer (TCA0 or TCB0) with an interrupt in MCC
- [ ] Keep a short list of the LEDs to show
- [ ] Light the next LED in the list on each interrupt
- [ ] Refresh the whole list at 100 Hz or more
- [ ] Set brightness with the on-time of each LED

**Test:** three LEDs look steady, with no flicker and no faint "ghost" LEDs, while the main
loop does other work.

### Step 3: I2C bus

New files: `i2c_bus.c`, `i2c_bus.h`

- [ ] Wrap the MCC `TWI0_WriteRead()` and `TWI0_Write()` calls in register read/write functions
- [ ] Add a timeout, so a missing chip cannot freeze the watch
- [ ] Check that the RTC answers at `0x52`
- [ ] Read accelerometer register `0x0F` (`WHO_AM_I`) and expect `0x33`

**Test:** one hour LED per chip: steady = found, blinking = not found.

### Step 4: Real-time clock

New files: `rtc.c`, `rtc.h`

- [ ] Read seconds, minutes and hours (registers `0x00` to `0x02`, BCD format)
- [ ] Convert between BCD and binary
- [ ] Write a time to the RTC
- [ ] Check the power-on flag (`PORF`) to detect that the time was lost
- [ ] When the time was lost, start from the build time (`__TIME__`)

**Test:** set the time, wait 10 minutes and compare with a phone. Reset only the MCU: the
time must be kept.

> The RTC has no backup supply on this board, so the time is lost when the battery is changed.

### Step 5: Clock face (v0.1)

New files: `clock_face.c`, `clock_face.h`

- [ ] Hour LED: `hour % 12`
- [ ] Minute LED: `minute`
- [ ] Optional moving dot for the seconds
- [ ] Clear error pattern when the RTC does not answer

**Test:** check the changes at xx:59 to xx:00, 12:59 to 1:00 and 23:59 to 0:00.

### Step 6: Light sensor and brightness

New files: `light.c`, `light.h`

- [ ] Switch the sensor on (PA1), wait for it to settle, read AIN7, switch it off
- [ ] Take the reading with the LEDs off, so the watch does not measure itself
- [ ] Record readings in the dark, indoors and in sunlight
- [ ] Turn the readings into about 8 brightness levels
- [ ] Add smoothing and hysteresis, so the brightness does not jump

**Test:** cover and uncover the sensor. The brightness changes smoothly and stays readable
both in the dark and outdoors.

### Step 7: Sleep and low power (v0.2)

- [ ] Measure the current with the display on, before changing anything
- [ ] Turn the display off after a few seconds
- [ ] Use Power-Down sleep while the display is off
- [ ] Switch off the ADC, timer and light sensor before sleeping
- [ ] Turn off the RTC `CLKOUT` output, which is not connected on this board
- [ ] Turn off the accelerometer's internal SA0 pull-up, because SA0 is tied to GND
- [ ] Review the brown-out detector setting for active mode
- [ ] Wake periodically with the RTC interrupt (PA2) until step 8 is ready
- [ ] Estimate the battery life

**Test:** the sleep current is in the microamp range, and the watch always wakes up and
shows the right time.

| Mode | Measured current |
|---|---|
| Display on, full brightness | |
| Display on, dimmest | |
| Sleep | |

### Step 8: Accelerometer and wake on motion (v0.3)

New files: `accel.c`, `accel.h`

- [ ] Configure the LIS2DE12 (8-bit low-power mode, low data rate)
- [ ] Read X, Y and Z, and note the axis directions on the wrist
- [ ] Set up the motion interrupt on INT1 (PA6)
- [ ] Wake the MCU and show the time on that interrupt
- [ ] Tune threshold and duration
- [ ] Measure the sleep current again

**Test:** raising the wrist shows the time. Lying on a table, the watch stays asleep.

### Step 9: User input and settings

New files: `input.c`, `input.h`

- [ ] Check that SW1 and SW2 work on the assembled board
- [ ] Debounce, and tell short presses from long presses
- [ ] Time-setting mode: hours, then minutes, then save
- [ ] Settings: wake on motion on/off, and sensitivity
- [ ] Store the settings in EEPROM
- [ ] If the buttons cannot be used: try accelerometer taps instead

**Test:** set the time without a computer. The settings are still there after a battery change.

### Step 10: Final testing (v1.0)

- [ ] Enable the watchdog
- [ ] Low-battery warning
- [ ] Compare the time with a phone after 24 hours and after 7 days
- [ ] Wear the watch for a week and log any problems
- [ ] Add photos, usage and battery life to the README
- [ ] Tag the release `v1.0`

## Working method

- One branch or pull request per step, for example `step-1-led-driver`.
- Commit when the test passes, and tick the boxes in the same commit.
- Keep your own code out of `mcc_generated_files/`, because MCC can overwrite it.
- Keep interrupt handlers short: set a flag and do the work in the main loop.
- The first board self-test, in commit `76bff8c`, is a working reference for most drivers.
