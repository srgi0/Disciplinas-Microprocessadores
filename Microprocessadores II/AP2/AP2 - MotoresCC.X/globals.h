#ifndef GLOBALS_H
#define	GLOBALS_H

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



// ...........GPIOs...................

#define vel_ref PORTBbits.RB1
#define M2_direction PORTBbits.RB6
#define M1_direction PORTBbits.RB7


#define IN1 PORTDbits.RD4
#define IN2 PORTDbits.RD5
#define IN3 PORTDbits.RD6
#define IN4 PORTDbits.RD7


// GENERAL




// USART
unsigned char flag_rx = 0;
unsigned char n = 0;
_Bool m = 0;

unsigned char byte_received;
unsigned char digit_received;
unsigned int number_received = 0;


// EEPROM
/*
 EEPROM 01h -> MSBs (2)
 EEPROM 02h -> LSBs (8)
    -> 10bits: (0 -> 1023). 1024 velocity values
 */
#define address1 0x01
#define address2 0x02
#define word1 (unsigned int)(eeprom_read(address1) << 8) + (eeprom_read(address2))

#define address3 0x03
#define address4 0x04
#define word2 (unsigned int)(eeprom_read(address3) << 8) + (eeprom_read(address4))







#endif	/* GLOBALS_H */