#ifndef MSSP_MASTER_H
#define	MSSP_MASTER_H

#include <xc.h>

void I2C_Master_Init (const unsigned long bound_rate);
void I2C_Master_Wait(void);
void I2C_Master_Start(void);
void I2C_Master_RepeatedStart(void);
void I2C_Master_Stop(void);
void I2C_Master_Write (unsigned short d);
unsigned short I2C_Master_Read (unsigned short a);

void I2C_Master_Restart (void);


#endif	/* MSSP_MASTER_H */