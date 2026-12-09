#include <xc.h>
#include "adc.h"
//#include "ssd.h"
#include "digital_keypad.h"
//#include "ecu2.h"
#include "can.h"
#include "msg.h"
#include "clcd.h"
#include "ecu2.h"


#define _XTAL_FREQ 20000000UL

#define OFF 0
#define LEFT 1
#define RIGHT 2
#define HAZARD 3
//PORTB = PORTB&(0x0C);


unsigned long delay;
unsigned char key = ALL_RELEASED;
unsigned char ind_flag;
unsigned char prev_ind_flag =0;

unsigned int rx_id = 0;          // Initialize to 0 to avoid garbage match
unsigned char rx_data[8];
unsigned char rx_len = 0;

//for RPM
//static unsigned char ssd[MAX_SSD_CNT];
//static unsigned char digit[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};

void process_indicator(unsigned char ind_flag)
{   
    //toggling the two LSB LED's for left indication 
    if(ind_flag == LEFT)
    {
        if(delay++ == 100)
        {
            RB0=!RB0;
            RB1=!RB1;
            RB6=RB7=0;
            delay=0;
            clcd_print("<- ",LINE2(12));
            
            
        }
        
        
    }else if(ind_flag == RIGHT)
    {
        if(delay++ == 100)
        {
            RB6=!RB6;
            RB7=!RB7;
            RB0=RB1=0;
            delay=0;
            clcd_print("-> ",LINE2(12));
        }
        
    }
    //toggling both LSB and MSB LED's for hazard indication
    else if(ind_flag == HAZARD)
    {
        if(delay++ == 100)
        {
            RB6=!RB6;
            RB7=!RB7;
            RB0=!RB0;
            RB1=!RB1;
            delay=0;
            clcd_print("HZ ",LINE2(12));
            
        }
       
    }
    //turning off all the indicators
    else if(ind_flag == OFF)
    {
        RB0=RB1=RB6=RB7=0;
        clcd_print("OFF ",LINE2(12));
    }
    
}


void init_con(){
   // init_adc();
 
    init_clcd();
    TRISB=TRISB & 0X3C;
       init_can();
    
}



void main(void) {
    init_con();
    CLEAR_DISP_SCREEN ;
    
    while(1){
        
     
    clcd_print("SP ", LINE1(0));
    clcd_print("GR ", LINE1(3));
    clcd_print("RPM ",LINE1(7));
    clcd_print("IND ",LINE1(12));
        
    can_receive(&rx_id, rx_data, &rx_len);

    if(rx_id == INDICATOR_MSG_ID){
    
    
    //left indicator
    if(*rx_data == SWITCH1)
    {
        ind_flag = LEFT;
    }
    //right indicator
    else if(*rx_data== SWITCH4)
    {
        ind_flag = RIGHT;
    }
    //hazard indicator
    else if(*rx_data == SWITCH2)
    {
        ind_flag = HAZARD;
    }
    //turn off the indicator
    else if(*rx_data == SWITCH3)
    {
        ind_flag = OFF;
    }
     
    //calling the process indicator function to turn on the user selected indicator
    process_indicator(ind_flag);
    } else if (rx_id == RPM_MSG_ID)
    {
        rx_data[rx_len]='\0';
        clcd_print((char *)rx_data, LINE2(7));
        
    }
    if (rx_id == GEAR_MSG_ID)
    {
        rx_data[rx_len] = '\0';
        clcd_print((char *)rx_data, LINE2(3));
    }else if (rx_id == SPEED_MSG_ID)
    {
        rx_data[rx_len] = '\0';
        clcd_print((char *)rx_data, LINE2(0));
    }

    }
}  

    

