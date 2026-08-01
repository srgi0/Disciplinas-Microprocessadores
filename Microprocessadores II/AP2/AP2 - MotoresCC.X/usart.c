#include <xc.h>
#include "globals.h"
#include "usart.h"

// Send char
void putch (char byte){
    while (!PIR1bits.TXIF)
        continue;
    TXREG = byte;
}

// Send string
void send_str (const char * str){
    while (*str){
        putch(*str++);
    }
}