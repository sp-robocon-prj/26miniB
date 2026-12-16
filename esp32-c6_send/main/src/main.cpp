/*
*/
#include <stdio.h>
#include "esp_log.h"
#include "twai/twai.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "Arduino.h"
#include <cmath>
static const char *TAG = "MAIN";//シリアルを発信している場所を示す
class oto{
    public:
    void note(int octave,int musical_scale){
        ledcChangeFrequency(pin,(440 * std::pow(2.00 , ((octave-4)*((musical_scale-9)/12)) )),bit);
    }
    void rest(){
        ledcChangeFrequency(pin,20000,bit);
    }
    oto(uint8_t _pin,uint8_t _bit,int _BPM){
        pin=_pin;
        bit=_bit;
        BPM=_BPM;
        sound=240.0/BPM/4;
        ledcAttach(pin,800,bit);
        ledcWrite(pin,0);
    }
    private:
    uint8_t pin;
    uint8_t bit;
    int BPM;
    float sound;
};

uint8_t kani[8]={0,1,2,3,4,5,6,7};
TWAI_Frame read_data;
oto sound(19,8,120);
//vTaskDelay(pdMS_TO_TICKS(0));
extern "C" void app_main(){
    twai_setup(GPIO_NUM_5,GPIO_NUM_4,500*1000,5,set_uint8_t);
    //twai_setup(txのピン,rxのピン,ビットレート,送信キューの深さ(大きさ),受け取る型)
    ledcWrite(19,127);
    while (1) {
        /*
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
        //*/

        vTaskDelay(pdMS_TO_TICKS(1000));
        ledcChangeFrequency(19,440,8);
        ledcWrite(19,127);
        vTaskDelay(pdMS_TO_TICKS(1000));
        ledcChangeFrequency(19,880,8);
        ledcWrite(19,127);
        vTaskDelay(pdMS_TO_TICKS(1000));
        ledcChangeFrequency(19,1760,8);
        ledcWrite(19,127);
    }

}

 
    