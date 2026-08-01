#include <xc.h>
#include "globals.h"
#include "ad_conversion.h"

void amost1 (unsigned int *value) { // passa o "0ch" (posição da memória)
    __delay_ms(50);
    
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE);
    
    // Joga o resultado da operação à direita p/ a posição de memória de value.
    *value = (unsigned int) (ADRESH << 8) + ADRESL;
    // não precisa de retorno.
}

unsigned int amost2 (void) {
    unsigned int value;
    __delay_ms(50);
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE); // reset por hardware quando a coversão termina
    
    // Armazenando o resultado de dois registradores (8+2=10bits) em uma única
    // variável de 32 bits.
    value = (unsigned int) (ADRESH << 8) + ADRESL;
    // value e [0,1023]
    
    return value;
}