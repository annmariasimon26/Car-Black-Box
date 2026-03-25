/* 
 * File:   clcd.h
 */

#ifndef CLCD_H
#define	CLCD_H

#define _XTAL_FREQ                  20000000 // micrcontroller clock frequency
// tris register decide wheather a pin is output or input
#define CLCD_DATA_PORT_DDR          TRISD //port d controls clcd data lines
#define CLCD_RS_DDR                 TRISE2//rs pin direction
#define CLCD_EN_DDR                 TRISE1// enable pin direction

//clcd port mapping
#define CLCD_DATA_PORT              PORTD// send charactr or command
#define CLCD_RS                     RE2  //  slect command or data
#define CLCD_EN                     RE1//enable/disable

#define INST_MODE                   0 //instrcution mode sends command
#define DATA_MODE                   1// send characters

#define HI                          1
#define LOW                         0

#define LINE1(x)                    (0x80 + x)
#define LINE2(x)                    (0xC0 + x)

//lcd initialisation command
#define EIGHT_BIT_MODE              0x33 // to startup lcd
//set display configuration
#define TWO_LINES_5x8_8_BIT_MODE    0x38 // 
//to clear display
#define CLEAR_DISP_SCREEN           0x01
//display on cursor off
#define DISP_ON_AND_CURSOR_OFF      0x0C//00001100 d=1display on  c=0cursor off,b=0 blink off

void init_clcd(void);
void clcd_putch(const char data, unsigned char addr);
void clcd_print(const char *str, unsigned char addr);

#endif	/* CLCD_H */

