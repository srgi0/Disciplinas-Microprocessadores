#include <xc.h>
#include "MCP23008.h"
#include "mssp_master.h"
#include "globals.h"


void MCP23008_Write_Reg(unsigned char reg, unsigned char value) {
    I2C_Master_Start();
    I2C_Master_Write(MCP23008_address);
    I2C_Master_Write(reg);
    I2C_Master_Write(value);
    I2C_Master_Stop();
}

unsigned char MCP23008_Read_Reg (unsigned char reg) {
    unsigned char value;
    
    I2C_Master_Start();
    I2C_Master_Write(MCP23008_address);
    I2C_Master_Write(reg);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(MCP23008_address | 0x01);
    value = I2C_Master_Read(0);
    I2C_Master_Stop();
    
    return value;
}

// ----------------------------------------------------------------------------

// ..........................KEYPAD4x4.........................................
  
void MCP23008_KeyPad_Init (void) {
    /*
    Register Row 1 Row 2 Row 3 Row 4 Col 1 Col 2 Col 3 Col 4
    GPIO       1     1     1     1     0     0     0     0     0xF0
    INTCAP    ?    ?     ?     ?    ?    ?     ?     ?     ?
    IODIR      1     1     1     1     0     0     0     0     0xF0
    INTCON     1     1     1     1     0     0     0     0     0xF0
    DEFVAL     1     1     1     1     0     0     0     0     0xF0
    GPINTEN    1     1     1     1     0     0     0     0     0xF0
    GPPU       0     0     0     0     1     1     1     1     0x0F
     */
    MCP23008_Write_Reg(MCP_GPPU,0x0F);      // activating weak pull-up resistors for COLs
    MCP23008_Write_Reg(MCP_IODIR,0xF0);     // setting pins input/output
    MCP23008_Write_Reg(MCP_GPIO,0xF0);      // setting pins initial values
    MCP23008_Write_Reg(MCP_INTCON,0xF0);    // setting interrupt relation with DEFVAL reg
    MCP23008_Write_Reg(MCP_DEFVAL,0xF0);    // choosing the value to be compared
    MCP23008_Write_Reg(MCP_GPINTEN,0xF0);   // enabling the pins to interrupt-on-change events
}

char MCP23008_KeyPad_Scan (void) {
    unsigned char r, c, aux;
    char key;
    
    // 1. Determine Rows:
    r = MCP23008_Read_Reg(MCP_INTCAP);  // Ex: INTCAP:  1 1 1 0  0 0 0 0
    
    MCP23008_Write_Reg(MCP_GPINTEN,0x00);
    // 2. Reconfigure registers to read COLs:
    MCP23008_Write_Reg(MCP_GPIO,0x0F);
    MCP23008_Write_Reg(MCP_IODIR,0x0F);
    MCP23008_Write_Reg(MCP_INTCON,0x0F);
    MCP23008_Write_Reg(MCP_DEFVAL,0x0F);
    MCP23008_Write_Reg(MCP_GPINTEN,0x0F);
    
    // 3. Determine COLs:
    c = MCP23008_Read_Reg(MCP_GPIO);    // Ex: GPIO:    0 0 0 0  1 1 0 1
    
    // 4. Calculate which key was pressed:
    aux = ~(r + c);                     /* Ex: r+c:     1 1 1 0  1 1 0 1
                                            ~(r+c):     0 0 0 1  0 0 1 0  
                                         */
    switch (aux){       // mapping the keys
        case 0b10001000:
            key = '1';
            break;
        case 0b10000100:
            key = '2';
            break;
        case 0b10000010:
            key = '3';
            break;
        case 0b10000001:
            key = '\0';
            break;
        case 0b01001000:
            key = '4';
            break;
        case 0b01000100:
            key = '5';
            break;
        case 0b01000010:
            key = '6';
            break;
        case 0b01000001:
            key = '\0';
            break;
        case 0b00101000:
            key = '7';
            break;
        case 0b00100100:
            key = '8';
            break;
        case 0b00100010:
            key = '9';
            break;
        case 0b00100001:
            key = '\0';
            break;
        case 0b00011000:
            key = '*';
            break;
        case 0b00010100:
            key = '0';
            break;
        case 0b00010010:
            key = '#';
            break;
        case 0b00010001:
            key = '\0';
            break;
        default:
            key = '?';
            break;
    }
    
    MCP23008_Write_Reg(MCP_GPINTEN,0x00);
    // 5. Swap I/O Back to Original Setup:
    MCP23008_Write_Reg(MCP_IODIR,0xF0);     // setting pins input/output
    MCP23008_Write_Reg(MCP_GPIO,0xF0);      // setting pins initial values
    MCP23008_Write_Reg(MCP_INTCON,0xF0);    // setting interrupt relation with DEFVAL reg
    MCP23008_Write_Reg(MCP_DEFVAL,0xF0);    // choosing the value to be compared
    MCP23008_Write_Reg(MCP_GPINTEN,0xF0);
    
    MCP23008_Write_Reg(MCP_IODIR,~MCP23008_Read_Reg(MCP_IODIR));     // setting pins input/output
    MCP23008_Write_Reg(MCP_GPIO,~MCP23008_Read_Reg(MCP_GPIO));      // setting pins initial values
    MCP23008_Write_Reg(MCP_INTCON,~MCP23008_Read_Reg(MCP_INTCON));    // setting interrupt relation with DEFVAL reg
    MCP23008_Write_Reg(MCP_DEFVAL,~MCP23008_Read_Reg(MCP_DEFVAL));    // choosing the value to be compared
    MCP23008_Write_Reg(MCP_GPINTEN,~MCP23008_Read_Reg(MCP_GPINTEN));
    
    // 6. Wait for key release:
    while (MCP23008_Read_Reg(MCP_INTF)){
        __delay_ms(5);  // Instead of waiting, MCU could set a timer that interrupts every 5 ms
    }
    
    return key;
}