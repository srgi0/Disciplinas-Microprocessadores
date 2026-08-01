#include <xc.h>
#include "globals.h"
#include "mssp_master.h"

void I2C_Master_Init (const unsigned long bound_rate){
    SSPADD = (int) (_XTAL_FREQ/(4*bound_rate)) - 1;   // (page 82)
    
    SSPCON = 0b00101000;    // Master Mode
    /*	   	   ||||||||
               |||||||SSPM0     (Synchronous Serial Port Mode Select bit)
               ||||||SSPM1      (Synchronous Serial Port Mode Select bit)
               |||||SSPM2       (Synchronous Serial Port Mode Select bit)
               ||||SSPM3        (Synchronous Serial Port Mode Select bit)
               |||CKP           (SCK Release Control bit (Unused in Master Mode))
               ||SSPEN          (Synchronous Serial Port Enable bit)
               |SSPOV           (Receive Overflow Indicator bit)
               WCOL             (Write Collision Detect bit)
     */
    SSPCON2 = 0b00000000;
    SSPSTAT = 0b00000000;   // basically for reading
    
    TRISCbits.TRISC3 = 1;
    TRISCbits.TRISC4 = 1;
}

void I2C_Master_Wait(void){ // C Language: all non 0 varues activates the while loop condition
    while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
}

void I2C_Master_Start(void){
    I2C_Master_Wait();
    SSPCON2bits.SEN = 1;    // (Automatically cleared by hardware)
}

void I2C_Master_RepeatedStart(void){
    I2C_Master_Wait();
    SSPCON2bits.RSEN = 1;   // (Automatically cleared by hardware)
}

void I2C_Master_Stop(void){
    I2C_Master_Wait();
    SSPCON2bits.PEN = 1;    // (Master mode only) (Automatically cleared by hardware)
}

// Manda para o barramento
void I2C_Master_Write (unsigned short d){
    I2C_Master_Wait();
    SSPBUF = d;
}

// Recebe do barramento
unsigned short I2C_Master_Read (unsigned short a){
    unsigned short temp;
    
    I2C_Master_Wait();
    SSPCON2bits.RCEN = 1;   // Enable receive (Master Mode only)
    I2C_Master_Wait();      // Waits end of communication
    temp = SSPBUF;
    I2C_Master_Wait();
    SSPCON2bits.ACKDT = (a)?0:1;    // (Master Receive mode only)
    SSPCON2bits.ACKEN = 1;   // (Master Receive mode only) (Automatically cleared by hardware)
    
    return temp;
}



void I2C_Master_Restart (void) {
    I2C_Master_Stop();
    I2C_Master_Start();
}