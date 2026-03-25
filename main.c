/*
 * File:   main.c
 * Author: annma
 *
 * Created on 3 March, 2026, 10:50 AM
 */

//PORTb PORTD TRISB predefined as address
#include "main.h"
//turn off WDT
#pragma config WDTE = OFF

static void init_config() 
{
 
    init_clcd();
    init_i2c(100000);
    init_ds1307();
    init_digital_keypad();
    init_adc();
}


void main(void) {
    init_config(); //initialise first
    
    
       
    unsigned char operation_flag = DEFAULT_SCREEN;//default
    unsigned char event[3] = "ON"; //initially
    unsigned char speed =0;
    unsigned char key;
    unsigned char *gear[] = {"GN","GR","G1","G2","G3","G4"};
    unsigned char gr =0;
    log_event(event,speed);//when thee is a change in fn we need to store
    
    while (1) 
    {
        //speed control
        speed = read_adc()/10; //0to1023 scale to 0to99
        if(speed >= 100)
        {
            speed =99; //max value
        }
        
        key = read_digital_keypad(STATE);
        for(int i=300;i--;i); // for bouncing effect
        if(key == SW1) //event collision
        {
            strcpy(event,"C "); //copy strings
                log_event(event,speed);
        }
        else if(key == SW2 && gr < 6) //increment gn,gr,g1,-4 , how long inc
        {
            strcpy(event,gear[gr]);
            
            gr++;
                log_event(event,speed);
        }
        else if (key == SW3 && gr >0)//decrement , how long dec 0
        {
            gr--;
            strcpy(event,gear[gr]);
            log_event(event,speed);
        }
        //verifyign weather in default screen
        else if(operation_flag ==DEFAULT_SCREEN && (key == SW4|| key ==SW5))
        
            

            switch(operation_flag)
        {
            case DEFAULT_SCREEN: //// display time ev speed only when dashboard that is default
                display_dashboard(event,speed); // event and speed user input, rtc -time
                break;
                
        
        }
    }
    return;
}
