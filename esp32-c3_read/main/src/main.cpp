
#include <stdio.h>
#include "esp_log.h"
#include "twai/twai.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "Arduino.h"
#include <cmath>
uint8_t kani[8]={0,1,2,3,4,5,6,7};
extern "C" void app_main(){
    twai_setup(GPIO_NUM_5,GPIO_NUM_4,500*1000,5,set_uint8_t);
    while(1){
        twai_send_uint8_t(111,false,kani,8);
    }
}