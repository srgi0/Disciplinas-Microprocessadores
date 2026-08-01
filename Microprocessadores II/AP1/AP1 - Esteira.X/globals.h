#ifndef GLOBALS_H
#define	GLOBALS_H
#endif	/* GLOBALS_H */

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

// ...........CONSTANTS...................

#define M1 PORTCbits.RC0        // output
#define M2 PORTCbits.RC1        // output
#define Alarm PORTCbits.RC2     // output

#define A_sensor PORTBbits.RB4  // input
#define B_sensor PORTBbits.RB5  // input

// ..........TIMER.......................
/*
#define Ncounts 5

#define Counter (TMR0 - 251)
// 256 -> 5
// 252 -> 1
*/
// ..........LCD.......................

/* LCD: Always define: */
#define LCD_nbits 4             // number of LCD data bits
#define LCD_RS	PORTDbits.RD1   // LCD command/character selection
#define LCD_EN	PORTDbits.RD0   // LCD enable pin

/* LCD: define on 8 bits mode: */
//#define LCD_dat PORTD           // LCD byte for command and character

/* LCD: define on 4 bits mode: */
#define LCD4	PORTDbits.RD4   // bit 4 of lcd
#define LCD5	PORTDbits.RD5   // bit 5 of lcd
#define LCD6	PORTDbits.RD6   // bit 6 of lcd
#define LCD7	PORTDbits.RD7   // bit 7 of lcd

// VARIABLES

unsigned char Score[1];   // receive converted char value of TMR0
volatile unsigned int Counter = 0;
volatile unsigned char Counter5 = 0;
