/*
 Library usage depends of a library for the MCU Master (I2C protocol)
 */

#ifndef MCP23008_H
#define	MCP23008_H

#include <xc.h> 



#define MCP23008_address 0b01000000

// Registers addresses
#define MCP_IODIR   0x00
#define MCP_IPOL    0x01
#define MCP_GPINTEN 0x02
#define MCP_DEFVAL  0x03
#define MCP_INTCON  0x04
#define MCP_IOCON   0x05
#define MCP_GPPU    0x06
#define MCP_INTF    0x07
#define MCP_INTCAP  0x08
#define MCP_GPIO    0x09
#define MCP_OLAT    0x0A


void MCP23008_Write_Reg(unsigned char reg, unsigned char value);
unsigned char MCP23008_Read_Reg (unsigned char reg);
void MCP23008_Init (unsigned char);


// ----------------------------------------------------------------------------

// ..........................KEYPAD4x4.........................................

volatile char MCP_key;     // char value of keypad map

void MCP23008_KeyPad_Init (void);
char MCP23008_KeyPad_Scan (void);


#endif