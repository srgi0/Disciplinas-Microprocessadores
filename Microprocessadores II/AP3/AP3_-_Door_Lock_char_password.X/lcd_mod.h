/*
 * LCD Library
 * Author: David Nascimento Coelho
 * Last Update: 2018/05/11
 */

#ifndef LCD_MOD_H
#define	LCD_MOD_H


/*
 * Always define the pins:
 *      LCD_EN
 *      LCD_RS
 * If 4 bits mode, define the number of control bits
 *      LCD_nbits = 4
 *      default: LCD_nbits = 8
 * For 4 bits, define:
 *      LCD_D4
 *      LCD_D5
 *      LCD_D6
 *      LCD_D7
 * For 8 bits, define:
 *      LCD_dat 
 * Functions
 * void lcd_cmd(unsigned char data);   // 
 * void lcd_char(unsigned char data);  // 
 * void lcd_init(void);                // 
 * void lcd_clear(void);               // 
 * void lcd_shutdown(void);            // 
 * void lcd_puts(unsigned char *vector, unsigned char LENGHT); // 
 * void lcd_goto(unsigned char lin, unsigned char col);         // 
 */

// CONSTANTS

// Conditions of use
#define M4BITS_1        0x28 // 0b00101000 - 4b, 2 lin, 5x7      - 40 us
#define M4BITS_2        0x2C // 0b00101100 - 4b, 2 lin, 5x10     - 40 us
#define M8BITS_1        0x30 // 0b00110000 - 8b, 1 lin, 5x7      - 40 us
#define M8BITS_2        0x38 // 0b00111000 - 8b, 2 lin, 5x7      - 40 us
// Display Control
#define SEM_CURSOR      0x0C // 0b00001100 - liga LCD sem cursor - 40 us
#define COM_CURSOR      0x0E // 0b00001110 - liga LCD com cursor - 40 us
// Operation mode
#define CURSOR_DIR      0x06 // 0b00000110 - cursor indo p dir   - 40 us
// Other commands
#define AVANCA_CURSOR   0x14 // 0b00010100 - cursor p direita    - 40 us
#define RECUA_CURSOR    0x10 // 0b00010000 - cursor p esquerda   - 40 us
// LCD 16x2 or 16x4
#define LCD16_LIN1      0x80 // Endereço da primeira linha na RAM do LCD
#define LCD16_LIN2      0xC0 // Endereço da segunda linha na RAM do LCD
#define LCD16_LIN3      0x90 // Endereço da terceira linha na RAM do LCD
#define LCD16_LIN4      0xD0 // Endereço da quarta linha na RAM do LCD
// LCD 20x2
#define LCD20_LIN1      0x80 // Endereço da primeira linha na RAM do LCD
#define LCD20_LIN2      0xC0 // Endereço da segunda linha na RAM do LCD
#define LCD20_LIN3      0x94 // Endereço da terceira linha na RAM do LCD
#define LCD20_LIN4      0xD4 // Endereço da quarta linha na RAM do LCD

// ------------------------------------------------

// ..........LCD...........................................................

/* LCD: Always define: */
#define LCD_nbits 4             // number of LCD data bits
#define LCD_RS	PORTDbits.RD1   // LCD command/character selection
#define LCD_EN	PORTDbits.RD0   // LCD enable pin

/* LCD: define on 8 bits mode: */
//#define LCD_dat PORTD           // LCD byte for command and character

/* LCD: define on 4 bits mode: */
#define LCD4	PORTDbits.RD4   // bit 4 of lcd
#define LCD5	PORTDbits.RD5   // bit 5 of lcd
#define LCD6	PORTDbits.RD6   // bit 6 of lcd
#define LCD7	PORTDbits.RD7   // bit 7 of lcd




// FUNCTIONS

void lcd_cmd(unsigned char data);   // 
void lcd_char(unsigned char data);  // 
void lcd_init(void);                // 
void lcd_clear(void);               // 
void lcd_shutdown(void);            // 
void lcd_puts(unsigned char *vector, unsigned char LENGHT);  // 
void lcd_goto(unsigned char lin, unsigned char col);         // 


// ------------ MOD ------------------
void envia_nibble_lcd(char dado);
void envia_byte_lcd(char endereco,char dado);
inline void escreve_lcd(char c);
void putch (char data);

#endif