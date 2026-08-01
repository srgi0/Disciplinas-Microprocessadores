#ifndef DS1621_H
#define	DS1621_H

#include <xc.h>

/*
Measures temperatures from -55°C to +125°C in 0.5°C increments.
Temperature is read as a 9?bit value (2-byte transfer)
Wide power supply range (2.7V to 5.5V)
 */


// --------------------------------------------------------------------

#define DS1621_address 0b10010000

#define TOUT PORTBbits.RB7


#define COUNT_REMAIN DS1621_ReadCounter()
#define COUNT_PER_C  DS1621_ReadSlope()
/*
< [x][x][x][x][x][x][x][x] : [x][0][0][0][0][0][0][0] >
         tempMSB                      tempLSB
 */
volatile signed char tempMSB;
volatile signed char tempLSB;
//#define TEMP_READ (unsigned short) (tempMSB << 1) + (tempLSB >> 7)
//#define TEMPERATURE (float) (TEMP_READ - 0.25 + (COUNT_PER_C - COUNT_REMAIN)/COUNT_PER_C)

#define DS1621_TH +1      // Temperature Low
#define DS1621_TL -2       // Temperature High


// .............Custom..........................

#define rgbR_therm  PORTCbits.RC5
#define rgbG_therm  PORTCbits.RC6
#define rgbB_therm  PORTCbits.RC7


// ------------------------------------------------------------------------------
signed char DS1621_ReadTemperature_MSB (void);
signed char DS1621_ReadTemperature_LSB (void);
void DS1621_ReadTemperature (volatile signed char *MSB, volatile signed char *LSB);

void DS1621_Write_TH (signed char TH);

void DS1621_Write_TL (signed char TL);

void DS1621_Write_Config (unsigned char config);
unsigned char DS1621_Read_Config (void);

unsigned char DS1621_ReadCounter (void);

unsigned char DS1621_ReadSlope (void);

void DS1621_StartConvertT (void);

void DS1621_StopConvertT (void);

// ...................Custom...................................
void DS1621_Init (unsigned char config);
void DS1621_TOUT (void);











#endif

