#include <xc.h>
#include <stdio.h>
#include "globals.h"
#include "pwm.h"
#include "usart.h"
#include "ad_conversion.h"

void __interrupt() myIsr(void) {
    
    // USART - Receive Interruption
    if (PIE1bits.RCIE && PIR1bits.RCIF){
        byte_received = RCREG;
        
        // convert {'0','1',...,'9'} to {.0,.1,...,.9}
        digit_received = byte_received - '0';
        
        flag_rx = 1;
        n++;
    }
    
    // RB7:RB4 Interruption
    if (INTCONbits.RBIE && INTCONbits.RBIF){
        INTCONbits.RBIF = 0;
        // change logic state active for RB7:RB4 interruption   
        
        // Motors rotation direction
        // M1
        if (M1_direction) {
            // clockwise
            IN1 = 1;
            IN2 = 0;
        }
        else{
            // counterclockwise
            IN1 = 0;
            IN2 = 1;
        }
        // M2
        if (M2_direction){
            // clockwise
            IN3 = 1;
            IN4 = 0;
        }
        else{
            // counterclockwise
            IN3 = 0;
            IN4 = 1;
        }
    }
}

void init(void) {
        
    // I/O
    PORTA = 0b00000000;
    PORTB = 0b00000000;
    PORTC = 0b00000000;
    PORTD = 0b00000000;
    PORTE = 0b00000000;

    TRISA = 0b00000011;
    TRISB = 0b11000010;
    TRISC = 0b10000000;
    TRISD = 0b00000000;
    TRISE = 0b00000000;

    // RB7:RB4 INTERRUPTION ---------------------------------------------------
    INTCON = 0b01001000;
    /*	   	   ||||||||
               |||||||RBIF  (RB7:RB4 interruption flag)
               ||||||INTF   (RB0 interruption flag)
               |||||TMR0IF  (TMR0 register inter flag)
               ||||RBIE     (=1 RB7:RB4 inter enable bit)
               |||INTE      (=1 RB0 inter enable bit)
               ||TMR0IE     (=1 TMR0 overflow inter enable bit)
               |PEIE		(=1 Peripheral Interrupt Enable bit)
               GIE			(=0 Global inter enable bit)
     */
    
    
    // EEPROM CONFIGURATION --------------------------------------------------
    EECON1 = 0b00000000; 
    /*	   	   ||||||||
               |||||||RD    (Read control bit)
               ||||||WR     (Write control bit)
               |||||WREN    (Write enable bit)
               ||||WRERR    (Error flag bit)
               |||0         (unimplemented)
               ||0          (unimplemented)
               |0           (unimplemented)
               EEPGD		(Program/Data select bit)
    */
    
    // A/D CONVERSION --------------------------------------------------------
    /*
     Conversor de 10 bits -> pode representar 1024 valores diferentes de tensão
        -> 0b0000000000 até 0b1111111111
     Tensão analógica de entrada de [0,5V] ou [VREF-,VREF+]
     Caso [0,5V]. a Resolução da conversão é de:
        -> Resolução = (5V - 0V)/(1023 - 0) = 4,88mV/bit
        -> 0V : 0b0000000000, 5V : 0b1111111111
     */
    /*
     Registers: 
        ADCON0
        ADCON1
        <ADRESH:ADRESL>
        PIE1 (caso interrupção)
        PIR1 (caso interrupção)
     */
    
    // Clock Conversion: Fosc/32 {aquisição de cada bit} (page 131)
    
    // O conversor so pode realizar a conversão de cada pino por vez
    ADCON0 = 0b10000001;
    /*	   	   ||||||||
               |||||||ADON      (A/D On bit)
               ||||||0          (Unimplemented)
               |||||GO/DONE'    (Initialize A/D Conversion)
               ||||CHS0         (Analog Channel Select bits)
               |||CHS1          (Analog Channel Select bits)
               ||CHS2           (Analog Channel Select bits)
               |ADCS0           (A/D Conv Clock Select bits)
               ADCS1            (A/D Conv Clock Select bits)
    */
    /* 
     Todos os pinos da Porta A como Analog Inputs
     Vref+ = Vdd / Vref- = Vss
     */
    ADCON1 = 0b10000000;
    /*	   	   ||||||||
               |||||||PCFG0     (A/D Port Configuration)
               ||||||PCFG1      (A/D Port Configuration)
               |||||PCFG2       (A/D Port Configuration)
               ||||PCFG3        (A/D Port Configuration)
               |||0             (Unimplemented)
               ||0              (Unimplemented)
               |ADCS2           (A/D Conv Clock Select bits)
               ADFM             (A/D Result Format Select bit)
    */
    /* Conversion right justified (10bits = 2bits + 8 bits)
        -> [][][][][][][x][x] [x][x][x][x][x][x][x][x][x][x]
                  ARESH                   ADRESL
     */
    
    
    // USART -----------------------------------------------------------------
    // Bits: SPEN, TX(pino), RX(pino)
    // Registers: INTCON, RCSTA, RCREG, TXREG, PIE1, TXSTA, SPBRG
    TXSTA = 0b00100100;
    /*	   	  ||||||||
              |||||||TX9D       (9th bit of Transmit Data)
              ||||||TRMT        (Transmit Shift Register Status bit)
              |||||BRGH         (High Baund Rate Select bit)
              ||||0             (Unimplemented)
              |||SYNC           (Sync or Async mode select bit)
              ||TXEN            (Transmit Enable bit)
              |TX9              (9-bit Transmition Enable bit)
              CSRC              (Clock Source Select bit)
    */
    
    SPBRG = 129; // Baund Rate (Datasheet page 114)
    
    RCSTA = 0b10010000;
    /*	   	  ||||||||
              |||||||RX9D       (9th bit of Received Data)
              ||||||OERR        (Error detection)
              |||||FERR         (Error detection)
              ||||ADDEN         (Dont care on 8 bit mode)
              |||CREN           (Continuous Receive Enable bit)
              ||SREN            (Dont care on Async mode)
              |RX9              (9-bit Receive Enable bit)
              SPEN              (Serial Port Enable bit)
    */
    
    PIE1 = 0b00100000;
    /*	   	 ||||||||
             |||||||TMR1IE      (TMR1 Overflow Interrupt Enable bit)
             ||||||TMR2IE       (TMR2 to PR2 Match Interrupt Enable bit)
             |||||CCP1IE        (CCP1 Interrupt Enable bit)
             ||||SSPIE          (Synchronous Serial Port Interrupt Enable bit)
             |||TXIE            (USART Transmit Interrupt Enable bit)
             ||RCIE             (USART Receive Interrupt Enable bit)
             |ADIE              (A/D Converter Interrupt Enable bit)
             PSPIE              (Parallel Slave Port R/W Interrupt Enable bit)
    */
    
    // CCP (CAPTURE/COMPARE/PWM) ----------------------------------------------
    /*
     PIC16F877A has 2 CCP (Capture/Compare/PWM) modules (Pin16 and Pin17)
     Depende de uma sincronização fornecida pelo TMR2
     CCPR1H -> não utilizado para o modo PWM do CCP.
     CCPRxL   CCPxX  CCPxY
     (8bits)  (1bit) (1bit) -> 10bits 
    */
    
    //CCPR1L = 0b10000000;    // 8 most significant bits of PWM 2
    CCP1CON = 0b00001100;
    /*          ||||||||
                |||||||CCP1M0   (CCP1 mode select bit)
                ||||||CCP1M1    (CCP1 mode select bit)
                |||||CCP1M2     (CCP1 mode select bit)
                ||||CCP1M3      (CCP1 mode select bit)
                |||CCP1X        (PWM least significant bits)
                ||CCP1Y         (PWM least significant bits)
                |0              (not implemented)
                0               (not implemented)
     */
    
    // 10000000 00 -> 512 (duty cycle 50%)
    
    // CCPR1H -> não utilizado para o modo PWM do CCP.
    // CCPR2L = 0b10000000;    // 8 most significant bits of PWM 2
    
    CCP2CON = 0b00001100;
    /*          ||||||||
                |||||||CCP2M0   (CCP2 mode select bit)
                ||||||CCP2M1    (CCP2 mode select bit)
                |||||CCP2M2     (CCP2 mode select bit)
                ||||CCP2M3      (CCP2 mode select bit)
                |||CCP2X        (PWM least significant bits)
                ||CCP2Y         (PWM least significant bits)
                |0              (not implemented)
                0               (not implemented)
     */
    /*
     Quando TMR == PR2, a onda PWM é setada
     Ela é resetada quando TMR2 == PWM On Period {<CCPRxL:CCPxX:CCPxY> (10bits)}
        -> Se <CCPRxL:CCPxX:CCPxY> > .1023, não ocorre TMR2 == PWM
     */
    
    /*
     PWM Total Period = [(PR2)+1]*4*Tosc*(TMR2 Prescale)
        -> (256)*(4)*(0,05µs)*(16) = 819,2 µs/1220,7 Hz (período máximo/menor frequência)
     PWM On Period = (<CCPRxL:CCPxX:CCPxY>)*Tosc*(TMR2 Prescale)
        -> (2^10)*(0,05µs)*(16) = 819,2 µs
     PWM Duty Cycle = (PWM On Period)/(PWM Total Period)
     */
    
    // PWM configurado para o período máximo.
    
    /* Quando PR2 == 255,
     Resolution = (1/1023)*100 = 0,1%
     */
    
    PR2 = 255;
    // para valores menores de PR2 o PWM começa a perder resolução
    
    T2CON = 0b00000111;     // Prescale: (1:16)
    /*	   	  ||||||||
              |||||||T2CKPS0    (TMR2 prescale)
              ||||||T2CKPS1     (TMR2 prescale)
              |||||TMR2ON       (TMR2 on bit)
              ||||TOUTPS0       (TMR2 output postscale)
              |||TOUTPS1        (TMR2 output postscale)
              ||TOUTPS2         (TMR2 output postscale)
              |TOUTPS3          (TMR2 output postscale)
              0                 (not implemented)
     */
}

void main(void) {
    init();     // GIE disabled  
    INTCONbits.GIE = 1;
    
    
    // Turn on motors
    IN1 = 1;
    IN2 = 0;
    IN3 = 1;
    IN4 = 0;
    if(!M1_direction){
        IN1 = 0;
        IN2 = 1;
    }
    if(!M2_direction){
        IN3 = 0;
        IN4 = 1;
    }
    
    printf("-> M1/M2: [%04d]/[%04d]",word1,word2);
    printf("-> M1/M2: ");
    
    // Infinity loop
    while (1) {
        
        // EEPROM Write -----------------------------------------------------       
        if (flag_rx){
            switch (n){
                case 1:
                    flag_rx = 0;
                    printf("[%c",byte_received);
                    number_received = number_received + 1000*digit_received;
                    break;
                case 2:
                    flag_rx = 0;
                
                    printf("%c",byte_received);
                    number_received = number_received + 100*digit_received;
                    break;
                case 3:
                    flag_rx = 0;
                
                    printf("%c",byte_received);
                    number_received = number_received + 10*digit_received;
                    break;
                case 4:
                    flag_rx = 0;
                    n = 0;
                
                    printf("%c]",byte_received);
                    number_received = number_received + digit_received;
                    
                    // Caso o número digitado seja maior que o limite (1023)
                    if(number_received > 1023)
                        number_received = 1023;
                    
                    // Selecionando Motor1/Motor2
                    // Motor 1
                    if (!m){
                        eeprom_write(address1, (unsigned char) ((number_received & 0b1100000000) >> 8));
                        eeprom_write(address2, (unsigned char) number_received & 0b11111111);
                        
                        printf("/");
                    }
                    // Motor 2
                    else{
                        eeprom_write(address3, (unsigned char) ((number_received & 0b1100000000) >> 8));
                        eeprom_write(address4, (unsigned char) number_received & 0b11111111);
                        
                        printf(". -> M1/M2: ");
                    }
                    
                    number_received = 0;
                    
                    m = ~m;
                    
                    break;
            }
        }
        
        // PWM and A/D Conversion --------------------------------------------
        if(vel_ref){
            // Motor 1
            // Selecionando <CHS2:CHS0> = 000 (AN0)
            ADCON0bits.CHS0 = 0;
            set_pwm1_duty_raw(amost2());
            //__delay_ms(100);
            // Motor 2
            // Selecionando <CHS2:CHS0> = 001 (AN1)
            ADCON0bits.CHS0 = 1;
            set_pwm2_duty_raw(amost2());
        }
        // PWM and EEPROM Read -----------------------------------------------
        else{
            set_pwm1_duty_raw(word1);
            set_pwm2_duty_raw(word2);
        }
    }
    
    return;
}