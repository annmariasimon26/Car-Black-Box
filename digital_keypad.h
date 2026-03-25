/* 
 * File:   digital_keypad.h
 * Author: annma
 *
 * Created on 27 January, 2026, 9:03 AM
 */
#ifndef DIGITAL_KEYPAD_H
#define	DIGITAL_KEYPAD_H

// digital keypad switches are connected to portb
#define KEY_PORT     PORTB
#define KEY_PORT_DDR TRISB

#define LEVEL           0
#define STATE           1

#define ALL_RELEASED     0x3F
#define SW1              0x3E
#define SW2              0x3D
#define SW3              0x3B
#define SW4              0x37
#define SW5              0x2F
#define SW6              0X1F


void init_digital_keypad(void);
unsigned char read_digital_keypad(unsigned char mode); //LEVEL STATE ,PASSING WEATHER EDGE /LEVEL TRIGGERING



#endif	/* DIGITAL_KEYPAD_H */


