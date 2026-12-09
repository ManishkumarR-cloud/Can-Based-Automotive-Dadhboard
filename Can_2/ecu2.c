
#include <xc.h>
#include "adc.h"
#include "ssd.h"
#include "digital_keypad.h"
#include "ecu2.h"
#include "can.h"
#include "msg.h"


#define _XTAL_FREQ 20000000UL
#define OFF 0
#define LEFT 1
#define RIGHT 2
#define HAZARD 3


//for indicator
unsigned long delay;
unsigned char key = ALL_RELEASED;
unsigned char ind_flag;
unsigned char prev_ind_flag =0;

uint16_t rx_id = 0;         // Initialize to 0 to avoid garbage match
unsigned char rx_data[8];
unsigned char rx_len = 0;

//for RPM
static unsigned char ssd[MAX_SSD_CNT];
static unsigned char digit[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};

/*uint16_t get_rpm()
{
    //Implement the rpm function
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
}

IndicatorStatus process_indicator()
{
    //Implement the indicator function
}*/

void get_rpm()
{
    //variable to store the rpm
    unsigned long converted_rpm= 0;
    
    //character array to store the rpm as characters 
    unsigned char str_rpm[5]={'\0'};
    
    //variable to store the adc value 
    unsigned long adc_reg_val;
    
    //reading the value from the ADC (potentiometer))
    adc_reg_val = read_adc(RPM_ADC_CHANNEL);
    
    //converting the 10bit value gievn by adc into RPM ranging from 0 to 6000
    converted_rpm = (adc_reg_val * 6000)/1023; 
    
    //storing the rpm value given by adc as character in the array
    str_rpm[3] = (converted_rpm % 10) + '0';
    str_rpm[2] = ((converted_rpm / 10) % 10) + '0';
    str_rpm[1] =((converted_rpm / 100) % 10 )+ '0'; 
    str_rpm[0] = (converted_rpm / 1000) + '0';
    
    //printing the rpm value in the SSD
    
    
    
    can_transmit(RPM_MSG_ID,str_rpm, 4);
    __delay_ms(80);                  // Short delay so key presses aren't missed
    can_receive(&rx_id, rx_data, &rx_len);

    if (rx_id == RPM_MSG_ID)
    {
        rx_data[4] = '\0';
        //clcd_print((char *)rx_data, LINE2(6));
        
        ssd[3] = digit[rx_data[3]-'0'];
        ssd[2] = digit[rx_data[2]-'0'];
        ssd[1] = digit[rx_data[1]-'0']; 
        ssd[0] = digit[rx_data[0]-'0'];
        display(ssd);
        
    }
    
}



void get_indicator_status()
{
    //reading the indicator switch from the user
    key = read_digital_keypad(STATE_CHANGE);
    
     can_transmit(INDICATOR_MSG_ID,&key, 1);
    __delay_ms(80);                 // Short delay so key presses aren't missed
    can_receive(&rx_id, rx_data, &rx_len);

    if (rx_id == INDICATOR_MSG_ID){
    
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
     //when ever the indicator changes(R to L / L to R), the previous indicator should turn off then only the current indicator should turn on
   /* if(ind_flag != prev_ind_flag)
    {
        PORTB = PORTB & 0x0C;
        prev_ind_flag = ind_flag;
    }
    */
    //calling the process indicator function to turn on the user selected indicator
    process_indicator(ind_flag);
}
}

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
            
        }
        /*else if(delay++ == 200)
        {
            delay=0;
            LEFT_IND_OFF();
            RIGHT_IND_ON();
        }*/
    }
    //toggling the two MSB LED's for right indication
    else if(ind_flag == RIGHT)
    {
        if(delay++ == 100)
        {
            RB6=!RB6;
            RB7=!RB7;
            RB0=RB1=0;
            delay=0;
        }
        /*else if(delay++ == 200)
        {
            delay = 0;
            RIGHT_IND_OFF();
            LEFT_IND_OFF();
        }*/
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
            
        }
        /*else if(delay++ == 200)
        {
            delay = 0;
            LEFT_IND_OFF();
            RIGHT_IND_OFF();
        }*/
    }
    //turning off all the indicators
    else if(ind_flag == OFF)
    {
        RB0=RB1=RB6=RB7=0;
    }
}
    
    
    
    
    
    