/*
 file digital_keypad.c
 */
#include <xc.h>
#include "digital_keypad.h"


void init_digital_keypad(void)
{
    // configure port b  as switch 012345 input
    KEY_PORT_DDR = KEY_PORT_DDR | 0x3F;
}
    unsigned char read_digital_keypad(unsigned char mode)
    {
        // CHECK WHICH KEY IS PRESSED and return
       static unsigned char once =1; //if not static always comes to0
     if(mode == LEVEL)
     {
         //return as long as key pressed
         return (KEY_PORT & 0x3F);//sw1 ,sw2,sw3,sw4,sw5,sw6,when pressed GIVES 0x3f, 3b,3e,3d,37 
         //if no switch pressed the above give ALL released  
     }
     else if(mode == STATE)
         // if mode is edge trigging //one time action
         //so how only should return the key here
     {
        if(((KEY_PORT & 0x3F) != ALL_RELEASED) && once) //switch pressed KEY_PORT & 0x3F != ALL_RELEASED  MEANS SOME ARE PRESSED
        {
            once =0;
            return (KEY_PORT & 0x3F);//sw 1 2 3 4 5 6
        }
        else if((KEY_PORT & 0x3F) == ALL_RELEASED)
        {
            //when switch released once back to 1
            once =1;
        }
        
     }
        return ALL_RELEASED; //IF NONE OF THE SWITCH IS PRESSED
    }
