#pragma config PBADEN = OFF // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital I/O on Reset)
#include <xc.h>                 // Inclusão das bibliotecas necessárias.
#include "lcd.h"
#include <stdio.h>
#define _XTAL_FREQ 4000000      // Define a frequência do critsal para 4 MHz.
unsigned char tON;         // Declara uma variável positiva de 8 bits.
void putch (char data){         // Função auxiliar para printar no LCD usando a função "printf()".
    escreve_lcd(data);
}

void main(void) {
// --------------------------------------. Configurações do TIMER2 .------------------------------------------
    T2CON = 0b00000111;     // Configuração geral do TIMER2(pré-scaler, pós-scaler e habilitação do TIMER2).
    //Pré: 1:16 e Pós: 1:1, dando um total de 16 vezes mais lento que o cristal.
    //PR2 = .255;           // Definição do ponto de estouro para .250.
    // Tempo de estouro = .255µs * 16 = 4080µs > 2000µs.
    
// -----------------------------------. Configurações da Interrupção do pino 33 (INT0) .----------------------
    TRISB = 0b00000001;     // Somente RB0 como entrada de Port B.
    INTCONbits.INT0IE = 1;  // Habilita a interrupção do pino 33 (INT0).
    
// -----------------------------------. Configurações do LCD .------------------------------------------------
    TRISD = 0;              // Toda a Porta D como saída.
    PORTD = 0;              // Garantir começo em zero.
    inicializa_lcd();       // Conjunto de comandos para uma inicialização do display.
    limpa_lcd();            // Limpa o display.
    caracter_inicio(1,0);   // Colocar o ponteiro na posição inicial (Linha 1 e Coluna 0).

// -----------------------------------. Configurações Gerais .------------------------------------------------
    GIE = 1;        // Habilitação geral das interrupções.
    GIEH = 1;       // Ativa globalmente interrupçãoes de alta prioridade.
    
// -----------------------------------. Leitor de Pulso em Funcionamento .------------------------------------
    while(1){                   // Loop infinito.
        caracter_inicio(1,0);   // Colocar o ponteiro do display na posição inicial (Linha 1 e Coluna 0).
        printf("T = %d us",tON*16);   // Printa no display LCD a string.
        // Multiplicado por 16 pois TMR2 tem um valor 16 vezes menor que 1µs, por causa do pré-scaler.
        __delay_ms(1);          // Função para gerar um delay de 1 ms.
    }
}

//-----------------------------------. Rotina de Interrupção .------------------------------------------------
void __interrupt(high_priority) interruptions(void){
    if(INT0IF){         // Verifica se o motivo da interrupção é devido a mudança de sinal lógico no INT0.
        INT0IF = 0;      // Reseta o bit que indica que a interrupção do INT0 ocorreu.
        if(INTEDG0 == 0){    // Verifica se a interrupção do INT0 está para borda de descida.
            tON = TMR2;     // Guarda o valor de contagem do TIMER2 na variável "tON".
        }
        INTCON2bits.INTEDG0 ^= 1; 
        // Inverte o parâmetro, em termos de borda de subida ou descida, para acontecer a interrupção.
        TMR2 = 0;       // Zera o valor da contagem do TIMER2 para ser efetuada uma nova contagem.
    }
}