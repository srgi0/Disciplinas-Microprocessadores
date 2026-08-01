#include <xc.h>
#include <stdlib.h>
#include "globals.h"
#include "lcd.h"

/* Interruption Service Routine */
void __interrupt() myIsr(void) {
    
    // RB0 Extern Interruption
    if (INTCONbits.INTE && INTCONbits.INTF){
        INTCONbits.INTF = 0;
        
        // Starting motors from start/pause (M1) and motor error verification
        if (M1 == M2) {
            M2 = 1;
            
            lcd_goto(2,0);
            lcd_puts("Score:",6);
        }
            
        // Switch motors action
        M1 = ~M1;
        M2 = ~M2;
        
        lcd_goto(1,0);
        if (M1){
            lcd_puts("M1 Working...",13);
        }
        else{
            lcd_puts("M2 Working...",13);
        }        
    }
    
    // RB7:RB4 Interruption (Sensors)
    if (INTCONbits.RBIE && INTCONbits.RBIF){
        INTCONbits.RBIF = 0;
        
        // up-to-low active for RB7:RB4
        // Alarm and prints on LCD
        
        // Pausa nos motores para retirar o pacote
        M1 = 0;
        M2 = 0;
        
        // O alarm atuará até que seja retirado o pacote do sensor
        Alarm = 1;
        lcd_goto(1,0);
        lcd_puts("Package on A.",13);
        while (A_sensor){
            
        }
        lcd_goto(1,0);
        lcd_puts("Package on B.",13);
        while (B_sensor){
            
        }
        Alarm = 0;
        lcd_goto(1,0);
        lcd_puts("Waiting...\n\n\n",13);
    }
    
    // TMR0 Interruption
    if (INTCONbits.TMR0IE && INTCONbits.TMR0IF){
        INTCONbits.TMR0IF = 0;
        
        // Estouro de contagem única
        TMR0 = 255;
        Counter++;
        Counter5++;
        
        lcd_goto(2,0);
        lcd_puts("Score:",6);
                
        itoa(Score,Counter,10);
        lcd_goto(2,7);
        lcd_puts(Score,2);
        lcd_puts("\n\n\n\n\n\n\n",7);    // clear the (Five!) message
        
        // A cada 5 pacotes transportados é printado no display
        if (Counter5 == 5){
            Counter5 = 0;
            
            lcd_goto(2,9);
            lcd_puts("(Five!)",7);
        }
    }
}

/* Set all Needed registers */
void init(void) {
    
    TMR0 = 255;     // estoura toda vez que acionar o Sensor C
    
    // I/O
    PORTA = 0b00000000;
    PORTB = 0b00000000;
    PORTC = 0b00000000;
    PORTD = 0b00000000;
    PORTE = 0b00000000;

    TRISA = 0b00010000;
    TRISB = 0b00110001;
    TRISC = 0b00000000;
    TRISD = 0b00000000;
    TRISE = 0b00000000;

    // INT EXT & TMR0
    OPTION_REG = 0b10101000;
    /*	   		   ||||||||
                   |||||||ps0 -> N/A
                   ||||||ps1 -> N/A
                   |||||ps2 -> N/A
                   ||||PSA (=1 Prescaler is assigned to the WDT)
                   |||T0SE (=0 (low-to-high) TMR0 source edge select bit)
                   ||T0CS (=1 (counter) TMR0 clock source select bit)
                   |INTEDG (int ext / =0 falling edge)
                   PORTB Pull-up enable (=1 disabled)
     */
    INTCON = 0b01111000;
    /*	   	   ||||||||
               |||||||RBIF  (RB7:RB4 interruption flag)
               ||||||INTF   (RB0 interruption flag)
               |||||TMR0IF  (TMR0 register inter flag)
               ||||RBIE     (=1 RB7:RB4 inter enable bit)
               |||INTE      (=1 RB0 inter enable bit)
               ||TMR0IE     (=1 TMR0 overflow inter enable bit)
               |PEIE		(=1 Timer0, RB Change, RB0)
               GIE			(=0 Global inter enable bit)
     */

    // CCP
    CMCON = 0x07; // desabilita modulos comparadores
}

void main(void) {
    init();     // GIE disabled
        
    lcd_init();
    __delay_ms(10);     // time for safe display start
    lcd_goto(1,0);
    lcd_puts("Waiting...", 10); // aguardando a inicialização dos motores
    
    INTCONbits.GIE = 1;     // enable global interruption bit
    
    // Infinity loop
    while (1) {
        
    }
    return;
}
