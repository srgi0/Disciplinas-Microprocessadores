#include <xc.h>
#include <stdio.h>
#include "globals.h"
#include "mssp_master.h"
#include "lcd_mod.h"
#include "MCP23008.h"
#include "DS1621.h"
#include "door_lock.h"



void Waiting_Attempt (void){
    lcd_clear();
    lcd_goto(1,0);
    printf("PWD: --------");
    lcd_goto(2,0);
    printf("Door LOCKED");
    lcd_goto(3,0);
    printf("Waiting...");
    lcd_goto(4,0);
    //printf("T: %d/%.1f/%d",DS1621_TL,TEMPERATURE,DS1621_TH);
    
    rgbR_door = 1;
    rgbG_door = 1;
    rgbB_door = 0;
    
    duty = 20;
    //eeprom_write(0x01,duty);
}

void Correct_Password (void){
    lcd_clear();
    lcd_goto(1,0);
    printf("PWD: ********");
    lcd_goto(2,0);
    printf("-> Correct PWD!");
    lcd_goto(3,0);
    printf("Door OPEN...");
    
    rgbR_door = 0;
    rgbG_door = 1;
    rgbB_door = 0;
    
    duty = 40;
    //eeprom_write(0x01,duty);
}

void Wrong_Password (void){
    lcd_clear();
    lcd_goto(1,0);
    printf("-> Wrong PWD!");
    lcd_goto(2,0);
    printf("Door LOCKED");
    lcd_goto(3,0);
    printf("* for continue");
    
    rgbR_door = 1;
    rgbG_door = 0;
    rgbB_door = 0;
    
    duty = 20;
    
    while (MCP_key != '*')
        MCP_key = MCP23008_KeyPad_Scan();
    
    Waiting_Attempt();
}