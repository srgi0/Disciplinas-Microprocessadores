#pragma CONFIG  FOSC = XT_XT          // Oscillator Selection bits (XT oscillator)
#pragma CONFIG  WDT = OFF             // Watchdog desabilitado
#pragma CONFIG  LVP = OFF             // Single-Supply ICSP disabled
#pragma config PBADEN = OFF          // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital I/O on Reset)

#include <xc.h>

#define _XTAL_FREQ 4000000          // Define a frequência do cristal como 4MHz.
#define TICKS_1SEC 8064.516129       // (1000000/124)
#define TICKS_1SEC_Z 8064.515205     //(1000000/124)-0.000924
#define TICKS_1MIN 60*TICKS_1SEC_Z
/*
 #define <nome_da_macro> <sequência_de_caracteres>
 Quando você usa esta diretiva, você está dizendo ao compilador para que, toda vez que ele encontrar o nome_da_macro no programa a ser
 compilado, ele deve substituí-lo pela sequência_de_caracteres fornecida. Isto é muito útil para deixar o programa mais geral.
 */

char disp1, disp0 = 0;      // Declarou 2 variáveis de 8 bits e as zerou.
char start = 0;
unsigned long tt;           // "unsigned" refere-se a criação de uma variável sem sinal (+ ou -).
unsigned long ticks = 0;    // Variáveis "int" têm 4 bytes.
// (int) 4 bytes -> 4 * 8 bits = 32 bits -> ticks: 0 ------------> (2^32-1) = 4,294,967,295.  [*]
// (char) 1 byte -> 8 bits -> 0 ------------> (2^8-1) = 255.
// (short) 2 bytes -> 16 bits -> 0 -----------> (2^16-1) = 65,535.

/*
 60min = 3600s = 3.6E9µs
   <---1.666E(-8)--->
 
 
 */

unsigned long getticks();   // Declaração da rotina "getticks".
void inline cod();          // Declaração da rotina "cod".
void inline buzzer();
//void cod1(char number);
//void cod2(char number);

void main(void) {
    
    TRISB = 0b01111111;       // RB7 como saída.
    PORTD = 0x60;               // Disp1|Disp0 (6|0min).
    TRISD = 0x00;              // Toda a Porta D como saída.
    
    disp1 = 6;             // 6 = 0b00000110.
    //disp0 = 0;
        // Disp1|Disp0 (6|0min).
    
    INTCONbits.INT0IE = 1;
    INTCON3bits.INT1IE = 1;
    //INT2IE = 1;
    INTCON2bits.INTEDG0 = 0;
    INTCON2bits.INTEDG1 = 0;
    
    IPEN = 0;
    GIE = 1; 
    PEIE = 1;
    
    T2CON = 0b00000101;     // Configuração geral do TIMER2, incluindo pré-scaler, pós-scaler e ativação do TIMER2. Normal.
    // Prescaler = 4. Postscaler = 1:1.
    // O prescales age diretamente na contagem do TMR2, modificando a proporção da frequência do cristal que é recebida. O postscaler está relacionado com a comparação do PR2 com o TMR2, relacionado com o TMR2IF.
    PR2 = 0x1E;           // Definição do ponto de estouro. Tempo de estouro = .30 * 4µs = 120µs.
    TMR2IE = 1;             // Habilitação da interrupção do TIMER2.
    
    while(1){
        if(start){
            tt = getticks();
            while(start){                       // O ciclo não tem um tempo de execução que se aproxime de 1 seg.
                if (getticks() - tt > TICKS_1MIN){
                    tt = getticks();
                    if(disp0 == 0){
                        disp0 = 9;
                        disp1--;
                    }
                    else{
                        disp0--;
                    }
                    cod();
                }
            }
        }
    }
 }
/* 
 * (1,000985 s)
 * (1,001857 s)
 * (1,001857 s)
*/
unsigned long getticks(){
    unsigned long tt;   // Ao declarar uma variável com mesmo nome em uma função em um mesmo programa, essa função têm o mesmo valor que a criada no prog principal antes de entrar a função.
    di();       // Desabilita todas interrupções.
    tt = ticks;
    ei();       // Habilita todas interrupções.
    return tt;
}

void inline cod(){
    PORTD = disp0 | (disp1 << 4);
    if(disp0 == 0 && disp1 == 0){
        buzzer();
    }
}

void buzzer(void){
    di();
    while(INT1IF == 0){
        RB7 = 1;
        __delay_ms(250);
        RB7 = 0;
        __delay_ms(1000);
    }
    ei();
}

void __interrupt(high_priority) ISR(void){
    if(TMR2IF){
     TMR2IF = 0;
     ticks++;       // A cada (4 * 30µs) + 4µs = 124µs essa operação ocorre. Logo, a cada (124µs * 4,294,967,295 =~ 8,876.27 mins) para "ticks" estourar.
    }
    
    if(INT1IF){
        INT1IF = 0;
        if(start){     // Reset.
            disp1 = 6;
            disp0 = 0;
            ticks = 0;
            start = 0;
            RB7 = 0;
            TMR2 = 0;
        }
        else{               // Definição da contagem.
            if(disp1 != 9){
                disp1++;
            }
            else{
                disp1 = 1;
            }
        }
        cod();
        __delay_ms(100);
    }
    
    if(INT0IF){
        INT0IF = 0;
        start ^= 1;    // Start / Pause.
    }
}