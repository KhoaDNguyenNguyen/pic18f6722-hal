#include "all.h"

int main(void) {
    Easy_System_Init();
    Easy_LCD_InitBigNumbers();
    Counter_Start();

    const char led7_text[] = "        HELLO-UTE        ";
    int8_t led7_offset = 17;
    int8_t led7_dir = -1; 
    uint8_t led7_rounds = 0;
    uint32_t last_led7_tick = 0;

    const char lcd_text[] = "                    Nguyen Nguyen Dang Khoa - 24161099                    ";
    int8_t lcd_offset = 0;
    uint32_t last_lcd_scroll_tick = 0;

    uint32_t last_lcd_tick = 0;
    uint32_t last_sec_tick = 0;

    uint8_t hh = 0, mm = 0, ss = 0;
    uint8_t page = 0;

    while (1) {
        Easy_System_Run();

        uint32_t current_time = Timer_GetMillis();

        if (Easy_Button_IsClicked(0) || Easy_Button_IsClicked(1)) {
            page = !page;
            Easy_LCD_ClearLine(1);
            Easy_LCD_ClearLine(2);
            Easy_LCD_ClearLine(3);
        }

        if (current_time - last_sec_tick >= 1000) {
            last_sec_tick = current_time;
            ss++;
            if (ss >= 60) {
                ss = 0;
                mm++;
                if (mm >= 60) {
                    mm = 0;
                    hh++;
                    if (hh >= 24) hh = 0;
                }
            }
        }

        if (current_time - last_led7_tick >= 250) {
            last_led7_tick = current_time;
            
            char buf[9];
            for (int i = 0; i < 8; i++) {
                buf[i] = led7_text[led7_offset + i];
            }
            buf[8] = '\0';
            Easy_LED7_PrintString(buf);

            led7_offset += led7_dir;

            if (led7_dir == -1) { 
                if (led7_offset < 0) {
                    led7_rounds++;
                    if (led7_rounds >= 3) {
                        led7_rounds = 0;
                        led7_dir = 1; 
                        led7_offset = 1; 
                    } else {
                        led7_offset = 17; 
                    }
                }
            } else { 
                if (led7_offset > 17) {
                    led7_rounds++;
                    if (led7_rounds >= 3) {
                        led7_rounds = 0;
                        led7_dir = -1; 
                        led7_offset = 16; 
                    } else {
                        led7_offset = 0; 
                    }
                }
            }
        }

        if (current_time - last_lcd_scroll_tick >= 300) {
            last_lcd_scroll_tick = current_time;
            
            char lcd_buf[21];
            for (int i = 0; i < 20; i++) {
                lcd_buf[i] = lcd_text[lcd_offset + i];
            }
            lcd_buf[20] = '\0';
            Easy_LCD_PrintString(0, 0, lcd_buf);

            lcd_offset++;
            if (lcd_offset > 54) {
                lcd_offset = 0;
            }
        }

        if (current_time - last_lcd_tick >= 100) {
            last_lcd_tick = current_time;
            
            if (page == 0) {
                int16_t raw_count = Counter_Get();
                if (raw_count >= 20) {
                    Counter_Stop();
                    raw_count = 20;
                }
                Easy_LCD_PrintFormat(0, 1, "%02d                  ", 20 - raw_count);
                
                Easy_LCD_PrintBigNum(0, 2, hh / 10);
                Easy_LCD_PrintBigNum(3, 2, hh % 10);
                Easy_LCD_PrintString(6, 2, "-");
                Easy_LCD_PrintString(6, 3, " ");
                Easy_LCD_PrintBigNum(7, 2, mm / 10);
                Easy_LCD_PrintBigNum(10, 2, mm % 10);
                Easy_LCD_PrintString(13, 2, "-");
                Easy_LCD_PrintString(13, 3, " ");
                Easy_LCD_PrintBigNum(14, 2, ss / 10);
                Easy_LCD_PrintBigNum(17, 2, ss % 10);
            } else {
                uint16_t dist = Easy_Distance_Get();
                Easy_LCD_PrintFormat(0, 1, "KHOANG CACH: %02d     ", dist);
                // Easy_LCD_PrintFormat(0, 2, "%02d-%02d-%02d          ", hh, mm, ss);
                Easy_RTC_Read();
                uint8_t h = Easy_RTC_GetHour();
                uint8_t m = Easy_RTC_GetMinute();
                uint8_t s = Easy_RTC_GetSecond();
                Easy_LCD_PrintFormat(0, 2, "%02d-%02d-%02d          ", h, m, s);
                
            }
        }
    }
    return 0;
}