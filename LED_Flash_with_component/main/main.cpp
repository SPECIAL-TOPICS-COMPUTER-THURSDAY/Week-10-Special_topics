#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "LED.h"

LED led1(16); 
LED led2(17); 
LED led3(5); 
LED led4(18); 
LED led5(19); 
LED led6(21); 
LED led7(22); 
LED led8(23); 

LED leds[] = {led1, led2, led3, led4, led5, led6, led7, led8};
const int NUM_LEDS = sizeof(leds) / sizeof(LED);

extern "C" void app_main(void)
{
    int i = 0;
    int direction = 1; // 1 for inwards, -1 for outwards
    while(1)
    {        
        // Turn all LEDs off first
        for(int j = 0; j < NUM_LEDS; j++) {
            leds[j].OFF();
        }

        // Turn on the two corresponding LEDs
        leds[i].ON();
        leds[NUM_LEDS - 1 - i].ON();

        vTaskDelay(100/portTICK_PERIOD_MS);

        i += direction;

        // Reverse direction at the ends
        if (i < 0 || i >= NUM_LEDS / 2) {
            direction *= -1;
            i += direction;
        }
    }
}
