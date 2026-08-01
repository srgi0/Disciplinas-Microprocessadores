// https://github.com/flyalways/zidane/tree/master/nand_mono/turnkey_xbb/i2c

#include <xc.h>
#include <stdio.h>
#include <string.h>
//
#include "globals.h"
#include "mssp_master.h"
#include "lcd_mod.h"
#include "MCP23008.h"
#include "door_lock.h"

// -----------------------------------------------------


void __interrupt() Interruptions() {   
    if (INTCONbits.INTE && INTCONbits.INTF) {
        
        MCP_key = MCP23008_KeyPad_Scan();
        attempt[0] = MCP_key;
        lcd_goto(1,5);
        printf("%c",MCP_key);
        __delay_ms(500); // time to view the key on LCD
        lcd_goto(4,0);
        printf("."); __delay_ms(500);
        printf("."); __delay_ms(500);
        printf("."); __delay_ms(500);
        
        if (strcmp(attempt,password)?0:1)
            Correct_Password();
        else
            Wrong_Password();

        //MCP23008_KeyPad_Init();
        
        __delay_ms(50);
        INTCONbits.INTF = 0;
    }
    
    // 50µs
    if (INTCONbits.TMR0IE && INTCONbits.TMR0IF){
        INTCONbits.TMR0IF = 0;
        
        cont++;
        
        if (cont <= duty){
            servo_pwm = 1;
        }
        else{
            servo_pwm = 0;
        }
        
        TMR0 = 256 - rec_tmr0 + TMR0;
    
    }
    // 20ms
    if (PIE1bits.TMR1IE && PIR1bits.TMR1IF){
        PIR1bits.TMR1IF = 0;
        
        
        cont = 0;
        TMR1 = 65536 - rec_tmr1 + TMR1;
    }
}

void init(void) {
    
    // I/O
    PORTA = 0b00000000;
    PORTB = 0b00000000;
    PORTC = 0b00000000;
    PORTD = 0b00000000;
    PORTE = 0b00000000;

    TRISA = 0b00000000;
    TRISB = 0b00000001;
    TRISC = 0b00000000;
    TRISD = 0b00000000;
    TRISE = 0b00000000;  
    
    
    // (_XTAL_FREQ/(4*bound_rate)) - 1
    I2C_Master_Init(100000);
    /*
    The PIC16F877A does NOT fully support any rate faster than 100kHz.
    */
    
    
    
    
    
    // TMR0 -----------------------------------------------------------------
    /*
     Registers: TMR0, INTCON, OPTION_REG.
     */
    OPTION_REG = 0b10000000;
    /*	   		   ||||||||
                   |||||||ps0   (Prescaler)
                   ||||||ps1    (Prescaler)
                   |||||ps2     (Prescaler)
                   ||||PSA      (Prescaler Assignment bit)
                   |||T0SE      (TMR0 Source Edge Select bit)
                   ||T0CS       (TMR0 Clock Source Select bit)
                   |INTEDG      (int ext / =0 falling edge)
                   RBPU'        (Pull-up enable (=1 disabled))
     */
    INTCON = 0b00110000;
    /*	   	   ||||||||
               |||||||RBIF  (RB7:RB4 interruption flag)
               ||||||INTF   (RB0 interruption flag)
               |||||TMR0IF  (TMR0 register inter flag)
               ||||RBIE     (RB7:RB4 inter enable bit)
               |||INTE      (RB0 inter enable bit)
               ||TMR0IE     (TMR0 overflow inter enable bit)
               |PEIE		(Timer0, RB Change, RB0 Peripherals)
               GIE			(Global inter enable bit)
     */
    
    
    TMR0 = 256 - rec_tmr0;
    // TMR0 overflow period = Tm*Ps0*rec_tmr0 = 0,2µs*2*125 = 50µs
    
    
    // TMR1 -----------------------------------------------------------------
    /*
     Registers: INTCON, PIR1, PIE1, TMR1L, TMR1H, T1CON.
     */
    PIE1bits.TMR1IE = 1;
    T1CON = 0b00010001;
    /*	   	  ||||||||
              |||||||TMR1ON (TMR1 On bit)
              ||||||TMR1CS  (TMR1 Clock Source Select bit)
              |||||T1SYNC'  (TMR1 External Clock Input Synchronization Control bit)
              ||||T1OSCEN   (TMR1 Oscillator Enable bit)
              |||T1CKPS0    (TMR1 Input Prescale)
              ||T1CKPS1     (TMR1 Input Prescale)
              |0            (Unimplemented)
              0             (Unimplemented)
     */
    TMR1 = 65536 - rec_tmr1;
    // TMR1 overflow period = Tm*Ps1*rec_tmr1 = 0,2µs*2*50000 = 20ms
    
    
    // CCP -------------------------------------------------------------------
    CMCON = 0x07;       // disable compare modules (podem interferir em outros
                        // periféricos).
}


void main(void) {
    init();
    lcd_init();
    lcd_goto(1,0);
    printf("Wait...");
    
    MCP23008_KeyPad_Init();
    __delay_ms(500);

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
    
    Waiting_Attempt();
    
    
    
    while (1) {
        
    }
    
    
    
    return;
}