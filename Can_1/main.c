

#include <xc.h>
#include "adc.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "msg.h"
#include "can.h"

#define _XTAL_FREQ 20000000UL

void get_speed(void);
void get_gear(void);

char gear[9][3] = {"ON","GN","G1","G2","G3","G4","G5","GR","C_"};

void main(void) {
    init_adc();
    init_clcd();
    init_matrix_keypad();
    init_can();

    clcd_print("Speed:    km/h", LINE1(0));
    clcd_print("Gear:", LINE2(0));

    while (1) {
        get_speed();
        get_gear();
    }

    return;
}

unsigned int rx_id = 0;          // Initialize to 0 to avoid garbage match
unsigned char rx_data[8];
unsigned char rx_len = 0;

void get_speed(void)
{
    unsigned long adc_value;
    unsigned long speed_value;
    char speed[3];
    

    adc_value = read_adc(CHANNEL4);

    speed_value = (adc_value * 99) / 1023;

    speed[0] = (speed_value / 10) + '0';
    speed[1] = (speed_value % 10) + '0';
    speed[2] = '\0';

    can_transmit(SPEED_MSG_ID, (unsigned char *)speed, 2);
    __delay_ms(10);                  // Short delay is enough for CAN frame
    can_receive(&rx_id, rx_data, &rx_len);

    if (rx_id == SPEED_MSG_ID)
    {
        rx_data[2] = '\0';
        clcd_print((char *)rx_data, LINE1(7));
    }
}

void get_gear(void)
{
    static unsigned char ind = 0;
    unsigned char key;
    unsigned int rx_id = 0;          // Initialize to 0 to avoid garbage match
    unsigned char rx_data[8];
    unsigned char rx_len = 0;

    key = read_switches(STATE_CHANGE);

    if (key == MK_SW1)
    {
        if (ind == 8)
        {
            ind = 1;
        }
        else if (ind < 7)
        {
            ind++;
        }
    }
    else if (key == MK_SW2)
    {
        if (ind == 8)
        {
            ind = 1;
        }
        else if (ind > 1)
        {
            ind--;
        }
    }
    else if (key == MK_SW3)
    {
        ind = 8;
    }

    can_transmit(GEAR_MSG_ID, (unsigned char *)gear[ind], 2);
    __delay_ms(10);                  // Short delay so key presses aren't missed
    can_receive(&rx_id, rx_data, &rx_len);

    if (rx_id == GEAR_MSG_ID)
    {
        rx_data[2] = '\0';
        clcd_print((char *)rx_data, LINE2(6));
    }
}