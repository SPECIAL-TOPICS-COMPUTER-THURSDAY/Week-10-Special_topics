//#include <stdio.h>

//void app_main(void)
//{

//}

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "LED.h"

// ผูกขาตามฮาร์ดแวร์
LED led1(16); 
LED led2(17); 
LED led3(5); 
LED led4(18); 
LED led5(19); 
LED led6(21); 
LED led7(22); 
LED led8(23); 

LED leds[] = {led1, led2, led3, led4, led5, led6, led7, led8};
#define N   (sizeof(leds)/sizeof(leds[0]))
#define DELAY(ms) vTaskDelay((ms)/portTICK_PERIOD_MS)

static inline void ALL_LED_OFF() {
    for (int i = 0; i < (int)N; ++i) leds[i].OFF();
}

extern "C" void app_main(void)
{
    const int d = 100; // หน่วงต่อเฟรม (ms)
    while (1) {
        // step 0..(2N-3): เข้า-ชนกลาง-ออก ครบหนึ่งรอบ
        for (int step = 0; step <= (int)(2*N - 3); ++step) {
            int l = (step < (int)N) ? step : (int)(2*N - 2 - step);
            int r = (int)(N - 1) - l;

            leds[l].ON();
            leds[r].ON();
            DELAY(d);
            leds[l].OFF();
            leds[r].OFF();
        }
        ALL_LED_OFF();
        DELAY(200);
    }
}
