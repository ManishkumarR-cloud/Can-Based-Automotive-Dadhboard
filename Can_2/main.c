#include <xc.h>
#include "adc.h"
#include "ssd.h"
#include "digital_keypad.h"
#include "ecu2.h"
#include "can.h"
#include "msg.h"





void init_config()
{
    TRISB = TRISB & 0X0C;  //configuring portb as output port
    PORTB = PORTB & 0x0C;   //storing the portb with zero it means making the LED's off
    
    init_adc();
    init_digital_keypad();
    init_ssd_control();
    init_can();
}

void main(void)
{
    //calling the configuration function
    init_config();
    
    while(1)
    {
        get_rpm();
        get_indicator_status();
          
    }
}

