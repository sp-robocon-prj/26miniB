/*
中央処理基盤
やりたいこと
・移動～目標指示システム
PCモード
PCが指定された座標に移動できるようルートを指示


*/
#include <stdio.h>
#include "esp_log.h"
#include "twai\twai.h"
#include "freertos\FreeRTOS.h"
#include "freertos\task.h"
#include <cmath>
#include "wifi\ESPIDF\common_components\wifi_udp\include\wifi_udp.h"
#include "wifi\ESPIDF\common_components\wifi_controller\include\wifi_controller.h"
#define ESP_serial(send,tag, format, ...) do {if(send){ESP_LOG_LEVEL_LOCAL(ESP_LOG_INFO, tag, format __VA_OPT__(,) __VA_ARGS__);}} while(0)
static const char *TAG = "MAIN";
TWAI_Frame read_data;
extern "C" void app_main(){
    twai_setup(GPIO_NUM_5,GPIO_NUM_4,500*1000,5,set_uint8_t);
    while(1){
        if(twai_read(&read_data)){
            ESP_LOGI(TAG,"read=%d,%d,%d,%d,%d,%d,%d,%d",
                read_data.data[0],
                read_data.data[1],
                read_data.data[2],
                read_data.data[3],
                read_data.data[4],
                read_data.data[5],
                read_data.data[6],
                read_data.data[7]
            );
        }
        else{
            ESP_LOGI(TAG,"No data");
        }
    }
}