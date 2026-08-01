#include <xc.h>
#include <stdio.h>
#include "globals.h"
#include "mssp_master.h"
#include "DS1621.h"
#include "lcd_mod.h"


signed char DS1621_ReadTemperature_MSB (void) {
    signed char temp_MSB;
    
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xAA);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    temp_MSB = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return temp_MSB;
}
signed char DS1621_ReadTemperature_LSB (void) {
    signed char temp_LSB;
    
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xAB);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    temp_LSB = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return temp_LSB;
}
/*
    This command reads the last temperature conversion result. The DS1621 will send 2 bytes, in the format
described earlier, which are the contents of this register.
    < [x][x][x][x][x][x][x][x] : [x][0][0][0][0][0][0][0] >
                temp_MSB                         temp_LSB
 */
void DS1621_ReadTemperature (volatile signed char *temp_MSB, volatile signed char *temp_LSB) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xAA);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    *temp_MSB = I2C_Master_Read(0);
    *temp_LSB = I2C_Master_Read(0);
    I2C_Master_Stop();
}

/*
    If R/ W is ?0? this command writes to the TH (HIGH TEMPERATURE) register. After issuing this
command, the next 2 bytes written to the DS1621, in the same format as described for reading
temperature, will set the high temperature threshold for operation of the TOUT output. If R/ W is ?1? the
value stored in this register is read back.
 */
void DS1621_Write_TH (signed char TH) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xA1);
    I2C_Master_Write(TH);
    I2C_Master_Stop();
}

/*
    If R/ W is ?0? this command writes to the TL (LOW TEMPERATURE) register. After issuing this
command, the next 2 bytes written to the DS1621, in the same format as described for reading
temperature, will set the high temperature threshold for operation of the TOUT output. If R/ W is ?1? the
value stored in this register is read back.
 */
void DS1621_Write_TL (signed char TL) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xA2);
    I2C_Master_Write(TL);
    I2C_Master_Stop();
}

/*
    If R/ W is ?0? this command writes to the configuration register. After issuing this command, the next
data byte is the value to be written into the configuration register. If R/ W is ?1? the next data byte read is
the value stored in the configuration register.
 */
void DS1621_Write_Config (unsigned char config) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xAC);
    I2C_Master_Write(config);   // only 2 last bits are configurable
    I2C_Master_Stop();
}
unsigned char DS1621_Read_Config (void) {
    unsigned char config;
    
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xAC);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    config = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return config;
}

/*
    This command reads the value of the counter byte. This command is valid only if R/ W is ?1?.
 */
unsigned char DS1621_ReadCounter (void) {
    unsigned char word;
    
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xA8);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    word = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return word;
}

/*
    This command reads the value of the slope counter byte from the DS1621. This command is valid only if
R/ W is ?1?
 */
unsigned char DS1621_ReadSlope (void) {
    unsigned char word;
    
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xA9);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(DS1621_address | 1);
    word = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return word;
}

/*
    This command begins a temperature conversion. No further data is required. In one?shot mode the
temperature conversion will be performed and then the DS1621 will remain idle. In continuous mode this
command will initiate continuous conversions.
 */
void DS1621_StartConvertT (void) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0xEE);
    I2C_Master_Stop();
}

/*
    This command stops temperature conversion. No further data is required. This command may be used to
halt a DS1621 in continuous conversion mode. After issuing this command, the current temperature
measurement will be completed and the DS1621 will remain idle until a Start Convert T is issued to
resume continuous operation.
 */
void DS1621_StopConvertT (void) {
    I2C_Master_Start();
    I2C_Master_Write(DS1621_address);
    I2C_Master_Write(0x22);
    I2C_Master_Stop();
}


// .................Custom................................

void DS1621_Init (unsigned char config) {
    DS1621_Write_Config(config);
    DS1621_Write_TH(DS1621_TH);
    DS1621_Write_TL(DS1621_TL);
    DS1621_StartConvertT();
}

void DS1621_TOUT (void) {
    if (!TOUT){
        __delay_ms(1);
        lcd_goto(4,12);
        __delay_ms(1);
        printf("HYST");
        
        rgbR_therm = 1;
        rgbG_therm = 1;
        rgbB_therm = 0;
    }
    else{
        __delay_ms(1);
        lcd_goto(4,12);
        __delay_ms(1);
        printf("\b\b\b\b");
        __delay_ms(1);
        lcd_goto(4,14);
        __delay_ms(1);
        printf("OK");
        
        rgbR_therm = 0;
        rgbG_therm = 1;
        rgbB_therm = 0;
    }
}