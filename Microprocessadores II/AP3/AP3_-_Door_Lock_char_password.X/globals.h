#ifndef GLOBALS_H
#define	GLOBALS_H

#include <xc.h>

// CONFIGURATION BITS

#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#define _XTAL_FREQ 20000000     // Processor frequency for delay functions
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = ON         // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3/PGM pin has PGM function; low-voltage programming enabled)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// .............................................................

#define testbit(var, bit) ((var) & (1 << (bit)))
#define setbit(var, bit) ((var) |= (1 << (bit)))
#define clrbit(var, bit) ((var) &= ~(1 << (bit)))
#define invbit(var, bit) ((var) ^= (1 << (bit)))


// ..............GENERAL.....................................

#define rgbR_door PORTBbits.RB1
#define rgbG_door PORTBbits.RB2
#define rgbB_door PORTBbits.RB3


// ...............SERVO-MOTOR....................................

#define servo_pwm PORTCbits.RC0

#define max_duty 40     // Max Angle (40*50µs = 2ms = +90º (180º))
#define min_duty 20     // Min Angle (20*50µs = 1ms = -90º (0º))

#define rec_tmr0 125    // number of tmr0 counts (50µs to overflow)
#define rec_tmr1 50000  // number of tmr1 counts (20ms to overflow) {20ms = 1/50Hz}

unsigned int cont = 0;

unsigned int duty = 20;    // iniciando o Duty Cycle do M no mínimo (door locked)






#endif