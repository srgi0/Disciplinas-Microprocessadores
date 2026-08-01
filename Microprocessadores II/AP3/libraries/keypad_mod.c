#include <xc.h>
#include "globals.h"
#include "keypad_mod.h"

unsigned char keypad4x3_analog_scan (unsigned int value) {
    switch (value) {
        case 300:
            return '0';
        case 341:
            return '1';
        case 512:
            return '2';
        case 1023:
            return '3';
        case 295:
            return '4';
        case 414:
            return '5';
        case 696:
            return '6';
        case 260:
            return '7';
        case 348:
            return '8';
        case 527:
            return '9';
        case 232:
            return '*';
        case 425:
            return '#';
        default:
            return '\0';
    }
}

unsigned char keypad4x3_digital_scan (void) {
    COL0(1); COL1(0); COL2(0);
    if      (ROW0) return '1';
    else if (ROW1) return '4';
    else if (ROW2) return '7';
    else if (ROW3) return '*';
    
    COL0(0); COL1(1); COL2(0);
    if      (ROW0) return '2';
    else if (ROW1) return '5';
    else if (ROW2) return '8';
    else if (ROW3) return '0';
    
    COL0(0); COL1(0); COL2(1);
    if      (ROW0) return '3';
    else if (ROW1) return '6';
    else if (ROW2) return '9';
    else if (ROW3) return '#';
    
    return '\0';
}