//*
#include <stdio.h>
#include "esp_log.h"
#include "twai/twai.h"
#include "I2C/I2C.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "wifi\ESPIDF\common_components\wifi_controller\include\wifi_controller.h"
#include "Arduino.h"
#include <cmath>
#include "driver\i2c_master.h"
static const char *TAG = "MAIN";//シリアルを発信している場所を示す
uint8_t kani[8]={0,1,2,3,4,5,6,7};
unsigned long count = 0;

extern "C" void app_main(){
    pinMode(1,INPUT);
    twai_setup(GPIO_NUM_5,GPIO_NUM_4,500*1000,5,set_uint8_t);
    
    while(1){
        //kani[0]=kani[0]+1;
        //if(kani[0]>254)kani[0]=0;
        //twai_send_uint8_t(111,false,kani,8);
        ESP_LOGI(TAG,"data=%d",analogRead(1));
        vTaskDelay(pdMS_TO_TICKS(1));
    }
    
}
//*/
