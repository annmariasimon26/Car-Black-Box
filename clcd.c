#include <xc.h>
#include "clcd.h"
// SENDS DATA OR COOMAND TO LCD
static void clcd_write(unsigned char byte, unsigned char mode)
{
    CLCD_RS = mode;
    CLCD_DATA_PORT = byte; //PUT DATA ON PORT ,SENDS 8 BIT DATA TO LCD DATA PINS
    
    //ENABLE PULSE
    CLCD_EN = HI; //lcd reads data only when enable pin gives pulse this is called latching data
    __delay_us(100); 
    CLCD_EN = LOW;
    
    __delay_us(4100);//wait lcd to process command
}
// FUNCTION TO PERFORM LCD STARTUP SEQUENCE
static void init_display_controller(void)
{
    /* Startup Time for the CLCD controller */
    __delay_ms(30);
    
    /* The CLCD Startup Sequence */
    // IT ENSURE LCD ENTER 8 BIT MODE
    clcd_write(EIGHT_BIT_MODE, INST_MODE); //OX33,0
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(1); 
    //DISPLAY CONFIGURE
    clcd_write(TWO_LINES_5x8_8_BIT_MODE, INST_MODE);
    __delay_us(100);
    //CLEAR SCREEN TO REMOVE GARBAGE CHARACTER
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
    clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
    __delay_us(100);
}

void init_clcd(void)
{
    /* Setting the CLCD Data Port as Output */
    CLCD_DATA_PORT_DDR = 0x00;
    
    /* Setting the RS and EN lines as Output */
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;
    
    init_display_controller();
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write(data, DATA_MODE);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    
    while (*str != '\0')
    {
        clcd_write(*str, DATA_MODE); 
        str++;
    }
}
