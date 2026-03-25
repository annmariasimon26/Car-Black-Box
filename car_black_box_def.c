
#include "main.h"
//all function definition
unsigned char clock_reg[3];//clock register array
char time[7]; //hhmmss
char log[11]; // hhmmssevsp //to store all into 1 variable
char pos =0;
void get_time()
{
    clock_reg[0] = read_ds1307(HOUR_ADDR);//HH->BCD
    clock_reg[1] = read_ds1307(MIN_ADDR);//MM->BCD
    clock_reg[2] = read_ds1307(SEC_ADDR);//SS->BCD
    //get time from rtc ,read, do conv
    
    //bcd to aci conv req an array
    // BCD to ASCII

// HH
time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
time[1] = (clock_reg[0] & 0x0F) + '0';

// MM
time[2] = ((clock_reg[1] >> 4) & 0x03) + '0';
time[3] = (clock_reg[1] & 0x0F) + '0';

// SS
time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';
time[5] = (clock_reg[2] & 0x0F) + '0';

time[6] = '\0';
}

void display_time()
{
    get_time();
    clcd_putch(time[0],LINE2(1));
    clcd_putch(time[1],LINE2(2));
    clcd_putch(':',LINE2(3));
    clcd_putch(time[2],LINE2(4));
    clcd_putch(time[3],LINE2(5));
    clcd_putch(':',LINE2(6));
    clcd_putch(time[4],LINE2(7));
    clcd_putch(time[5],LINE2(8));
    
}
void display_dashboard(unsigned char event[],unsigned char speed)
{
    //display event
    clcd_print("TIME    EV   SP",LINE1(1));
    //display time
    display_time();
    clcd_print(event,LINE2(10));
    
    clcd_putch(speed/10 + '0',LINE2(14));
    clcd_putch(speed%10 + '0',LINE2(15));
}
void log_car_event()
{
    ext_eeprom_24C02_str_write(0x05,log);
}


void log_event(unsigned char event[] ,unsigned char speed)

{
  
    get_time() //get time then load
    //time load
    
    strncpy(log,time,6);  //string to another string hhmmss copy only 6 into log array y strncpy
    strncpy(&log[6],event,2); //already copied upto 6
     
    log[8] =speed/10 +'0';
    log[9] =speed%10 +'0';
    log[10] = '\0'; // next write data in log to eeprom
    
    log_car_event();
}

