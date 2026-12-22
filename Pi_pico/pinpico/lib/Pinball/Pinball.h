#include <stdio.h>
#include "pico/stdlib.h"

#include "Switch.h"

#ifndef PINBALL_H
#define PINBALL_H
uint8_t Get_Changed_Switch(Switch* switches[] ,int count);

int Get_Simple_Lamp_Count();
int Get_Solenoid_Count();
int Get_Sound_Count();
int Get_Segment_Display_Count();
int Get_Segment_Display_Details();
int Get_Switch_Count();
int Get_Status_Simple_Lamp();
int Get_Status_Switch(int number_switch);

void init();




#endif