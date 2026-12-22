#include "Pinball.h"
#include "Switch.h"
bool pressed;
bool last_time;
void init()
{
    const uint LED_PIN = 25;  
    const uint BTN_PIN =6;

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
    return 4;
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
    return 7;
}
int Get_Status_Simple_Lamp()
{
    return 0;
}
int Get_Status_Switch(int number_switch)
{
    return 0;
}
                
uint8_t Get_Changed_Switch(Switch* switches[], int count )
{

    uint8_t states = 0;
    bool a_switch_is_pressed= false;

    for (int i = 0; i < count; i++)
    {
        if (switches[i]->has_changed())
        {
            if (switches[i]->is_pressed())
            {
                states = i;
                states  |= (1<< 7);
                a_switch_is_pressed = true;


            }
            else 
            {
                states = i;
                states &= ~(1 << 7);
                a_switch_is_pressed =true;
            }
            
        }

    }
    if (a_switch_is_pressed == false)
    {
        states = 127;
    }
    return states;

}