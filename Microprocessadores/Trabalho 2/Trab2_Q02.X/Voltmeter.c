#include <xc.h>
#include "lcd.h"
#include <stdio.h>

unsigned int resultado = 0;     // Variável que guarda o resultado da conversão.

void putch (char data){         // Função auxiliar para printar no LCD usando a função "printf()".
    escreve_lcd(data);
}

void main(void) {
// -----------------------------------. Configurações do Conversor A/D .--------------------------------- 
    ADCON2bits.ADFM = 1;        // Justifica o resultado da cnoversão para a direita.
    ADCON1bits.PCFG = 0b1110;   // Somente o pino 2 ser como entrada analógica (AN0).
    ADCON2bits.ADCS = 0b100;    // Clock do conversor A/D = Fosc/4.
    ADCON0bits.ADON = 1;        // Habilita a conversão A/D.
    PIE1bits.ADIE = 1;      // Habilita a interrupção do conversor A/D.
    GIEH = 1;               // Habilita as interrupções de alta prioridade.
    GIEL = 1;               // Habilita as interrupções de baixa prioridade.
    
// -----------------------------------. Configurações do LCD .---------------------------------
    TRISD = 0;              // Toda a Porta D como saída.
    PORTD = 0;              // Garantir começo em zero.
    inicializa_lcd();       // Conjunto de comandos para uma inicialização do display.
    limpa_lcd();            // Limpa o display.
    caracter_inicio(1,0);   // Colocar o ponteiro na posição inicial (Linha 1 e Coluna 0).

// -----------------------------------. Voltímetro em Funcinamento .---------------------------------
    while(1){
        di();                   // Desabilita todas interrupções.
        caracter_inicio(1,0);   // Colocar o ponteiro do display na posição inicial (Linha 1 e Coluna 0).
        ADCON0bits.GO = 1;      // Aciona o início da conversão do valor que está na entrada.
        ei();                   // Habilita todas interrupções.
        __delay_ms(500);        // Delay de 500 ms para não sobrecarregar o programa.
    }
}

void __interrupt(high_priority) Resultado_conversao(void){
    if(ADIF){
        ADIF = 0;      // Reseta o bit que indica que a interrupção do conversor ocorreu.
        resultado = ADRES;      // Guarda o resultada da conversão na variável "resultado".
        printf("Voltage = %.2f V.",resultado * (5./1024));  // Printa no display LCD a string.
    }
}

/*
 Entrada Analóica: 0 -> 5V
 Conversor A/D de 10 bits -> 2^10 = 1024, ou seja, são 1024 conversões possíveis de uma entrada que varia de 0 até 5 V. 0 -> 1023.
 Resolução: (5V - 0V) / 1024 = 0,0048828125 =~ 5 mV.
 Valor lido: V = ADRES * 5 mV.
 */