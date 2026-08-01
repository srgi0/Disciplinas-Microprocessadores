#include <xc.h>
#include "globals.h"
#include "pwm.h"

void set_pwm1_duty_percent (unsigned char percent){
    float var = 10.23 * percent;
    int value = (int) var;
    CCPR1L = (unsigned char) (value >> 2);
    CCP1CONbits.CCP1X = value&0b00000010;
    CCP1CONbits.CCP1Y = value&0b00000001;
}
void set_pwm2_duty_percent (unsigned char percent){
    float var = 10.23 * percent;
    int value = (int) var;
    CCPR2L = (unsigned char) (value >> 2);
    CCP2CONbits.CCP2X = value&0b00000010;
    CCP2CONbits.CCP2Y = value&0b00000001;
}


/* 
 raw input from 2 registers:
    -> [][][][][][][x][x] [x][x][x][x][x][x][x][x][x][x]
 */
void set_pwm1_duty_raw (unsigned int raw_input){
    CCPR1L = (unsigned char) (raw_input >> 2);
    CCP1CONbits.CCP1X = raw_input&0b00000010;
    CCP1CONbits.CCP1Y = raw_input&0b00000001;
}
void set_pwm2_duty_raw (unsigned int raw_input){
    CCPR2L = (unsigned char) (raw_input >> 2);
    CCP2CONbits.CCP2X = raw_input&0b00000010;
    CCP2CONbits.CCP2Y = raw_input&0b00000001;
}