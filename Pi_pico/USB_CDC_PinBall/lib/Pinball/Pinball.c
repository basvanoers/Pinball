#include "Pinball.h"
bool pressed;
bool last_time;
void init()
{
    const uint LED_PIN = 25;  
    const uint BTN_PIN =0;

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(BTN_PIN);
    gpio_set_dir(BTN_PIN, GPIO_IN);
    gpio_pull_up(BTN_PIN);

    
}
int i =0;
int Get_Simple_Lamp_Count()
{
    return 0;
}

int Get_Solenoid_Count()
{
    return 2;
}
int Get_Sound_Count()
{
    return 0;
}
int Get_Segment_Display_Count(){
    return 0;
}
int Get_Segment_Display_Details(){
    return 0;
}
int Get_Switch_Count()
{
    return 2;
}
int Get_Status_Simple_Lamp()
{
    return 0;
}
int Get_Status_Switch(int number_switch)
{
    return 0;
}
                
uint8_t Get_Changed_Switch()
{
    int output = 0;
    pressed = !gpio_get(0); // Active-low with pull-up
    
    
    if((pressed != last_time)&&(pressed ==true))
    {
        output = 0b10000000;
    }
    else if ((pressed != last_time)&&(pressed == false))
    {
        output = 0b00000000;
    }
    else 
    {
        output = 0b01111111;
    }
    last_time = pressed;
        
    return output;
}