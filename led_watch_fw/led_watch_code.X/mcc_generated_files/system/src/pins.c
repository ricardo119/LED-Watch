/**
 * Generated Driver File
 * 
 * @file pins.c
 * 
 * @ingroup  pinsdriver
 * 
 * @brief This is generated driver implementation for pins. 
 *        This file provides implementations for pin APIs for all pins selected in the GUI.
 *
 * @version Driver Version 1.1.0
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#include "../pins.h"

static void (*SCL_InterruptHandler)(void);
static void (*SDA_InterruptHandler)(void);
static void (*LIGHT_SENSOR_InterruptHandler)(void);
static void (*RTC_INT_InterruptHandler)(void);
static void (*LED_A3_InterruptHandler)(void);
static void (*LED_A4_InterruptHandler)(void);
static void (*LED_A5_InterruptHandler)(void);
static void (*ACCL_INT_InterruptHandler)(void);
static void (*LED_B2_InterruptHandler)(void);
static void (*LED_B3_InterruptHandler)(void);
static void (*LED_B4_InterruptHandler)(void);
static void (*LED_B5_InterruptHandler)(void);
static void (*LED_C0_InterruptHandler)(void);
static void (*LED_C1_InterruptHandler)(void);
static void (*BTN1_InterruptHandler)(void);
static void (*BTN2_InterruptHandler)(void);
static void (*LIGHT_PWR_InterruptHandler)(void);

void PIN_MANAGER_Initialize()
{

  /* OUT Registers Initialization */
    PORTA.OUT = 0x0;
    PORTB.OUT = 0x0;
    PORTC.OUT = 0x0;

  /* DIR Registers Initialization */
    PORTA.DIR = 0x2;
    PORTB.DIR = 0x0;
    PORTC.DIR = 0x0;

  /* PINxCTRL registers Initialization */
    PORTA.PIN0CTRL = 0x0;
    PORTA.PIN1CTRL = 0x0;
    PORTA.PIN2CTRL = 0x3;
    PORTA.PIN3CTRL = 0x4;
    PORTA.PIN4CTRL = 0x4;
    PORTA.PIN5CTRL = 0x4;
    PORTA.PIN6CTRL = 0x2;
    PORTA.PIN7CTRL = 0x4;
    PORTB.PIN0CTRL = 0x0;
    PORTB.PIN1CTRL = 0x0;
    PORTB.PIN2CTRL = 0x4;
    PORTB.PIN3CTRL = 0x4;
    PORTB.PIN4CTRL = 0x4;
    PORTB.PIN5CTRL = 0x4;
    PORTB.PIN6CTRL = 0x0;
    PORTB.PIN7CTRL = 0x0;
    PORTC.PIN0CTRL = 0x4;
    PORTC.PIN1CTRL = 0x4;
    PORTC.PIN2CTRL = 0xB;
    PORTC.PIN3CTRL = 0x9;
    PORTC.PIN4CTRL = 0x0;
    PORTC.PIN5CTRL = 0x0;
    PORTC.PIN6CTRL = 0x0;
    PORTC.PIN7CTRL = 0x0;

  /* PORTMUX Initialization */
    PORTMUX.CTRLA = 0x0;
    PORTMUX.CTRLB = 0x0;
    PORTMUX.CTRLC = 0x0;
    PORTMUX.CTRLD = 0x0;

  // register default ISC callback functions at runtime; use these methods to register a custom function
    SCL_SetInterruptHandler(SCL_DefaultInterruptHandler);
    SDA_SetInterruptHandler(SDA_DefaultInterruptHandler);
    LIGHT_SENSOR_SetInterruptHandler(LIGHT_SENSOR_DefaultInterruptHandler);
    RTC_INT_SetInterruptHandler(RTC_INT_DefaultInterruptHandler);
    LED_A3_SetInterruptHandler(LED_A3_DefaultInterruptHandler);
    LED_A4_SetInterruptHandler(LED_A4_DefaultInterruptHandler);
    LED_A5_SetInterruptHandler(LED_A5_DefaultInterruptHandler);
    ACCL_INT_SetInterruptHandler(ACCL_INT_DefaultInterruptHandler);
    LED_B2_SetInterruptHandler(LED_B2_DefaultInterruptHandler);
    LED_B3_SetInterruptHandler(LED_B3_DefaultInterruptHandler);
    LED_B4_SetInterruptHandler(LED_B4_DefaultInterruptHandler);
    LED_B5_SetInterruptHandler(LED_B5_DefaultInterruptHandler);
    LED_C0_SetInterruptHandler(LED_C0_DefaultInterruptHandler);
    LED_C1_SetInterruptHandler(LED_C1_DefaultInterruptHandler);
    BTN1_SetInterruptHandler(BTN1_DefaultInterruptHandler);
    BTN2_SetInterruptHandler(BTN2_DefaultInterruptHandler);
    LIGHT_PWR_SetInterruptHandler(LIGHT_PWR_DefaultInterruptHandler);
}

/**
  Allows selecting an interrupt handler for SCL at application runtime
*/
void SCL_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    SCL_InterruptHandler = interruptHandler;
}

void SCL_DefaultInterruptHandler(void)
{
    // add your SCL interrupt custom code
    // or set custom function using SCL_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for SDA at application runtime
*/
void SDA_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    SDA_InterruptHandler = interruptHandler;
}

void SDA_DefaultInterruptHandler(void)
{
    // add your SDA interrupt custom code
    // or set custom function using SDA_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LIGHT_SENSOR at application runtime
*/
void LIGHT_SENSOR_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LIGHT_SENSOR_InterruptHandler = interruptHandler;
}

void LIGHT_SENSOR_DefaultInterruptHandler(void)
{
    // add your LIGHT_SENSOR interrupt custom code
    // or set custom function using LIGHT_SENSOR_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for RTC_INT at application runtime
*/
void RTC_INT_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    RTC_INT_InterruptHandler = interruptHandler;
}

void RTC_INT_DefaultInterruptHandler(void)
{
    // add your RTC_INT interrupt custom code
    // or set custom function using RTC_INT_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_A3 at application runtime
*/
void LED_A3_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_A3_InterruptHandler = interruptHandler;
}

void LED_A3_DefaultInterruptHandler(void)
{
    // add your LED_A3 interrupt custom code
    // or set custom function using LED_A3_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_A4 at application runtime
*/
void LED_A4_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_A4_InterruptHandler = interruptHandler;
}

void LED_A4_DefaultInterruptHandler(void)
{
    // add your LED_A4 interrupt custom code
    // or set custom function using LED_A4_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_A5 at application runtime
*/
void LED_A5_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_A5_InterruptHandler = interruptHandler;
}

void LED_A5_DefaultInterruptHandler(void)
{
    // add your LED_A5 interrupt custom code
    // or set custom function using LED_A5_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for ACCL_INT at application runtime
*/
void ACCL_INT_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    ACCL_INT_InterruptHandler = interruptHandler;
}

void ACCL_INT_DefaultInterruptHandler(void)
{
    // add your ACCL_INT interrupt custom code
    // or set custom function using ACCL_INT_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_B2 at application runtime
*/
void LED_B2_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_B2_InterruptHandler = interruptHandler;
}

void LED_B2_DefaultInterruptHandler(void)
{
    // add your LED_B2 interrupt custom code
    // or set custom function using LED_B2_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_B3 at application runtime
*/
void LED_B3_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_B3_InterruptHandler = interruptHandler;
}

void LED_B3_DefaultInterruptHandler(void)
{
    // add your LED_B3 interrupt custom code
    // or set custom function using LED_B3_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_B4 at application runtime
*/
void LED_B4_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_B4_InterruptHandler = interruptHandler;
}

void LED_B4_DefaultInterruptHandler(void)
{
    // add your LED_B4 interrupt custom code
    // or set custom function using LED_B4_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_B5 at application runtime
*/
void LED_B5_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_B5_InterruptHandler = interruptHandler;
}

void LED_B5_DefaultInterruptHandler(void)
{
    // add your LED_B5 interrupt custom code
    // or set custom function using LED_B5_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_C0 at application runtime
*/
void LED_C0_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_C0_InterruptHandler = interruptHandler;
}

void LED_C0_DefaultInterruptHandler(void)
{
    // add your LED_C0 interrupt custom code
    // or set custom function using LED_C0_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LED_C1 at application runtime
*/
void LED_C1_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LED_C1_InterruptHandler = interruptHandler;
}

void LED_C1_DefaultInterruptHandler(void)
{
    // add your LED_C1 interrupt custom code
    // or set custom function using LED_C1_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for BTN1 at application runtime
*/
void BTN1_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    BTN1_InterruptHandler = interruptHandler;
}

void BTN1_DefaultInterruptHandler(void)
{
    // add your BTN1 interrupt custom code
    // or set custom function using BTN1_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for BTN2 at application runtime
*/
void BTN2_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    BTN2_InterruptHandler = interruptHandler;
}

void BTN2_DefaultInterruptHandler(void)
{
    // add your BTN2 interrupt custom code
    // or set custom function using BTN2_SetInterruptHandler()
}
/**
  Allows selecting an interrupt handler for LIGHT_PWR at application runtime
*/
void LIGHT_PWR_SetInterruptHandler(void (* interruptHandler)(void)) 
{
    LIGHT_PWR_InterruptHandler = interruptHandler;
}

void LIGHT_PWR_DefaultInterruptHandler(void)
{
    // add your LIGHT_PWR interrupt custom code
    // or set custom function using LIGHT_PWR_SetInterruptHandler()
}
ISR(PORTA_PORT_vect)
{ 
    // Call the interrupt handler for the callback registered at runtime
    if(VPORTA.INTFLAGS & PORT_INT7_bm)
    {
       LIGHT_SENSOR_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT2_bm)
    {
       RTC_INT_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT3_bm)
    {
       LED_A3_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT4_bm)
    {
       LED_A4_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT5_bm)
    {
       LED_A5_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT6_bm)
    {
       ACCL_INT_InterruptHandler(); 
    }
    if(VPORTA.INTFLAGS & PORT_INT1_bm)
    {
       LIGHT_PWR_InterruptHandler(); 
    }
    /* Clear interrupt flags */
    VPORTA.INTFLAGS = 0xff;
}

ISR(PORTB_PORT_vect)
{ 
    // Call the interrupt handler for the callback registered at runtime
    if(VPORTB.INTFLAGS & PORT_INT0_bm)
    {
       SCL_InterruptHandler(); 
    }
    if(VPORTB.INTFLAGS & PORT_INT1_bm)
    {
       SDA_InterruptHandler(); 
    }
    if(VPORTB.INTFLAGS & PORT_INT2_bm)
    {
       LED_B2_InterruptHandler(); 
    }
    if(VPORTB.INTFLAGS & PORT_INT3_bm)
    {
       LED_B3_InterruptHandler(); 
    }
    if(VPORTB.INTFLAGS & PORT_INT4_bm)
    {
       LED_B4_InterruptHandler(); 
    }
    if(VPORTB.INTFLAGS & PORT_INT5_bm)
    {
       LED_B5_InterruptHandler(); 
    }
    /* Clear interrupt flags */
    VPORTB.INTFLAGS = 0xff;
}

ISR(PORTC_PORT_vect)
{ 
    // Call the interrupt handler for the callback registered at runtime
    if(VPORTC.INTFLAGS & PORT_INT0_bm)
    {
       LED_C0_InterruptHandler(); 
    }
    if(VPORTC.INTFLAGS & PORT_INT1_bm)
    {
       LED_C1_InterruptHandler(); 
    }
    if(VPORTC.INTFLAGS & PORT_INT2_bm)
    {
       BTN1_InterruptHandler(); 
    }
    if(VPORTC.INTFLAGS & PORT_INT3_bm)
    {
       BTN2_InterruptHandler(); 
    }
    /* Clear interrupt flags */
    VPORTC.INTFLAGS = 0xff;
}

/**
 End of File
*/