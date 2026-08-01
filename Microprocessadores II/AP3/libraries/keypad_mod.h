#ifndef KEYPAD_MOD_H
#define	KEYPAD_MOD_H

#include <xc.h> // include processor files - each processor file is guarded. 
#include "MCP23008.h"

unsigned char aux;
#define ROW0 MCP23008_Read_Reg(MCP_GPIO) & 0b00000001                 // input
#define ROW1 MCP23008_Read_Reg(MCP_GPIO) & 0b00000010                 // input
#define ROW2 MCP23008_Read_Reg(MCP_GPIO) & 0b00000100                 // input
#define ROW3 MCP23008_Read_Reg(MCP_GPIO) & 0b00001000                 // input
#define COL0(value) aux = MCP23008_Read_Reg(MCP_GPIO); if(value) MCP23008_Write_Reg(MCP_GPIO, setbit(aux,4)); else MCP23008_Write_Reg(MCP_GPIO, clrbit(aux,4))   // output
#define COL1(value) aux = MCP23008_Read_Reg(MCP_GPIO); if(value) MCP23008_Write_Reg(MCP_GPIO, setbit(aux,5)); else MCP23008_Write_Reg(MCP_GPIO, clrbit(aux,5))   // output
#define COL2(value) aux = MCP23008_Read_Reg(MCP_GPIO); if(value) MCP23008_Write_Reg(MCP_GPIO, setbit(aux,6)); else MCP23008_Write_Reg(MCP_GPIO, clrbit(aux,6))   // output



unsigned char keypad4x3_analog_scan (unsigned int value);
unsigned char keypad4x3_digital_scan (void);




#endif

