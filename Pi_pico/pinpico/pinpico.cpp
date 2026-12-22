#include <stdio.h>
#include <stdarg.h>

#include <string.h>
#include <FreeRTOS.h>
#include <task.h>
#include "tusb.h"
#include "pico/stdlib.h"
#include "lib/Coil/Coil.h"
#include "lib/Switch/Switch.h"
#include "lib/LISY/LISY.h"
#include "lib/Pinball/Pinball.h"
#define ITF_DEBUG 0   // first CDC port  -> ttyACM0
#define ITF_LISY  1   // second CDC port -> ttyACM1 (MPF connects here)
bool turn;

Switch s1(19);
Switch s2(18);
Switch s3(8);
Switch s4(0);
Switch s5(1);
// c(pwm , en);
Coil c1(17,16);
Coil c2(7,11);
Coil c3(3,4);
Coil c4(12,15);


Switch* switches[] = {
    &s1,
    &s2,
    &s3,
    &s4,
    &s5
};

Coil* coils[] = {
    &c1,
    &c2,
    &c3,
    &c4
};


static void lisy_send_byte(uint8_t b)
{
    tud_cdc_n_write_char(ITF_LISY, b);
    tud_cdc_n_write_flush(ITF_LISY);
}

static void lisy_send_string(const char *s)
{
    tud_cdc_n_write(ITF_LISY, s, strlen(s));
    tud_cdc_n_write_char(ITF_LISY, 0x00);   // LISY strings end with 0x00
    tud_cdc_n_write_flush(ITF_LISY);
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char* pcTaskName)
{
    panic("stack overflow. Task: %s\n", pcTaskName);
}

void vApplicationMallocFailedHook()
{
    panic("Malloc failed");
}
static void dbg(const char *fmt, ...)
{
    if (!tud_cdc_n_connected(ITF_DEBUG)) return;

    char buf[64];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);

    if (n > 0) {
        if (n >= (int)sizeof buf) n = sizeof buf - 1;
        tud_cdc_n_write(ITF_DEBUG, buf, n);
        tud_cdc_n_write_flush(ITF_DEBUG);
    }
}

static void LISY(void* pvParameters)
{
    while (true) {
        tud_task();   // must be called often, it runs the USB stack

        while (tud_cdc_n_available(ITF_LISY)) {
            uint8_t b;
            if (tud_cdc_n_read(ITF_LISY, &b, 1) != 1) break;
            
            if(b != 0x29 && b!= 0x7F)
            {dbg("RX: %02X\r\n", b);
            }

            switch (b) {
            case GET_CONNECTED_HARDWARE:
                lisy_send_string("APC");
                break;
            case GET_FIRMWARE_VERSION:
                lisy_send_string("1.0");
                break;
            case GET_API_VERSION:
                lisy_send_string("0.8");
                break;
            case GET_SIMPLE_LAMP_COUNT:
                lisy_send_byte(Get_Simple_Lamp_Count());
                break;
            case GET_SOLENOID_COUNT:
                lisy_send_byte(Get_Solenoid_Count());
                break;    
            case GET_SOUND_COUNT:
                lisy_send_byte(Get_Sound_Count());
                break;
            case GET_SEGMENT_DISPLAY_COUNT:
                lisy_send_byte(Get_Segment_Display_Count());
                break;
            case GET_SEGMENT_DISPLAY_DETAILS:
                lisy_send_byte(Get_Segment_Display_Details());
                break;
            case GET_SWITCH_COUNT:
                lisy_send_byte(Get_Switch_Count());
                break;
            case GET_STATUS_SIMPLE_LAMP:
                lisy_send_byte(Get_Status_Simple_Lamp());
                break;
            case GET_STATUS_OF_SWITCH:
                uint8_t a;
                if (tud_cdc_n_read(ITF_LISY, &a, 1) != 1) break;
                lisy_send_byte(Get_Status_Switch(a));
                break;
            case GET_CHANGED_SWITCHES:
                lisy_send_byte(Get_Changed_Switch(switches,4));
               // dbg("RX: %02X\r\n",Get_Changed_Switch(switches,4) );
                break;

            case PULSE_SOLENOID:
                uint8_t sol_num;
                if(tud_cdc_n_read(ITF_LISY, &sol_num, 1) !=1) break;
                coils[sol_num]->pulse();
                break;
            case SET_SOLENOID_PULSE_TIME:
                    uint8_t coil_num;
                    while (tud_cdc_n_available(ITF_LISY)) {
                    
                    if (tud_cdc_n_read(ITF_LISY, &coil_num, 1) != 1)break;
                    }
                    uint8_t pulse_time;
                    while(tud_cdc_n_available(ITF_LISY))
                    {
                        if(tud_cdc_n_read(ITF_LISY, &pulse_time, 1)!= 1)break;
                    }
                    dbg("RX: %02X\r\n",pulse_time );

                    coils[coil_num]->Pulse_time_ms = 100;
                
                break;
            case INIT_RESET:
                lisy_send_byte(0x00);
                break;
            case WATCHDOG:
                lisy_send_byte(0x00);
                break;
            case CONFIGURE_HARDWARE_RULE_SOLENOID:
                for (int i =0;i<9; i++){
                    while (tud_cdc_n_available(ITF_LISY)) {
                    uint8_t c;
                    if (tud_cdc_n_read(ITF_LISY, &c, 1) != 1) break;
                     }
                }
                break;
            default:
                dbg("unknown command\r");
                dbg(" %02X\r\n", b);
                break;
            }
        }
vTaskDelay(1);
}
}

static void HardWare_Rules(void * pvParameters)
{
    while(1){
    
    if (s1.is_pressed())
    {
        if (c1.IS_ACTIVE)
        {
            c1.update();
        }
        else 
        {
            c1.turn_on();
        }

    }
    else{
        c1.turn_off();
    }
    if (s2.is_pressed())
    {
        if (c2.IS_ACTIVE)
        {
            c2.update();
        }
        else 
        {
            c2.turn_on();
        }

    }
    else{
        c2.turn_off();
    }
    if (s3.is_pressed())
    {
        if (c3.IS_ACTIVE)
        {
            c3.update();
        }
        else 
        {
            c3.turn_on();
        }

    }
    else{
        c3.turn_off();
    }
    if (s4.is_pressed())
    {
        if (c4.IS_ACTIVE)
        {
            c4.update();
        }
        else 
        {
            c4.turn_on();
        }

    }
    else{
        c4.turn_off();
    }
    vTaskDelay(1);
}

}
static void Update(void *pvParameters)
{

    while(1)
    {
        c1.update();
        c2.update();
        c3.update();
        c4.update();
        vTaskDelay(1);

    }


}
int main()
{
    //stdio_init_all();
    gpio_init(1);
    gpio_set_dir(1,0);
    init();
    tusb_init();
    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);
    xTaskCreate(LISY, "LED", configMINIMAL_STACK_SIZE,NULL, tskIDLE_PRIORITY,NULL);
    //xTaskCreate(HardWare_Rules, "hardware rules", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY,NULL);
    xTaskCreate(Update, "hardware rules", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL);
   
    vTaskStartScheduler();
    panic_unsupported();
    
    
    
    
    


}
   

    

