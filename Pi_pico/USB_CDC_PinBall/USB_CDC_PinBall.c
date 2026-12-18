#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "tusb.h"
#include "lib/LISY/LISY.h"
#include "lib/Pinball/Pinball.h"
#define ITF_DEBUG 0   // first CDC port  -> ttyACM0
#define ITF_LISY  1   // second CDC port -> ttyACM1 (MPF connects here)

// printf-style debug output on port 0, only if a terminal has it open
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

int main(void)
{
    init();
    tusb_init();

    while (true) {
        tud_task();   // must be called often, it runs the USB stack

        while (tud_cdc_n_available(ITF_LISY)) {
            uint8_t b;
            if (tud_cdc_n_read(ITF_LISY, &b, 1) != 1) break;

            dbg("RX: %02X\r\n", b);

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
                lisy_send_byte(Get_Changed_Switch());
                break;
            case INIT_RESET:
                lisy_send_byte(0x00);
                break;
            case WATCHDOG:
                lisy_send_byte(0x00);
                break;
            case CONFIGURE_HARDWARE_RULE_SOLENOID:
                for (int i =0;i<9; i++)
                {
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
    }
}