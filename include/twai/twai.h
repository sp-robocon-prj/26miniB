#include "esp_twai.h"
#include "esp_err.h"
#include "esp_twai_onchip.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
/*
※注意※
このヘッダーを二つのプログラムから読み込み、ESP32-C6みたいな2コアあるやつで
同時に動かすと変数の二重定義によってバグります

☆解説☆
CANの受信(読みとり)
通信がきたらtwai_read_uint8_tで受信する
受信したデータをxQueueSendFromISR()でキューに保存
twai_readでキューからデータを取り出し

ー使い方ー
twai_setupを呼ぶ(引数を渡す)
受信はif(twai_read){処理}みたいな感じで呼び出す

*/
/*
開発メモ
送信するまでに何をしているか
twai_node_transmitで送信キューに登録
config.tx_queue_depthで指定した数だけ送信キューをためる
適宜送信
config.tx_queue_depthで指定した値を超えたら待機させる<-これがタイムラグを発生させる
*/
#define set_uint8_t 1

uint8_t type;//typeで受信する型を変えたい
twai_node_handle_t node_hdl = NULL;//twaiコントローラーを管理するハンドル～識別番号的ななにか
twai_frame_t tx_frame;

static QueueHandle_t rx_queue = NULL;
typedef struct {
    uint32_t id;
    uint8_t len;
    bool extended;
    uint8_t data[8];
} TWAI_Frame;
esp_err_t twai_new_node_onchip(//twaiコントローラー生成(関数の引数をここで定義してる。本体は別のところにある)
    const twai_onchip_node_config_t *node_config,
    twai_node_handle_t *node_ret
);
esp_err_t twai_node_transmit(//送信する関数
    twai_node_handle_t node_hdl,//CANコントローラーをここで渡す
    const twai_frame_t *frame,//フレームをここで渡す
    int timeout_ms//送信までどれくらい待つかを指定できる。別の関数でやるから0にします
);

//gpio_num_t GPIOのPINを設定するためだけの型定義

static bool twai_read_uint8_t(twai_node_handle_t handle,const twai_rx_done_event_data_t *edata,void *user_ctx){// 受信時に実行される処理
    twai_frame_t rx_frame;
    uint8_t read_data[8];
    rx_frame.buffer=read_data;
    rx_frame.buffer_len=sizeof(read_data);
    if(twai_node_receive_from_isr(handle, &rx_frame) == ESP_OK){
        uint8_t len = rx_frame.header.dlc;
        if(len <= 8){
            TWAI_Frame packet ={
                .id = rx_frame.header.id,
                .len = len,
                .extended = rx_frame.header.ide,
            };
            memcpy(packet.data, read_data, len);
            //キュー"rx_queue"に登録(キューは一時的に保存するための変数、処理のこと)
            BaseType_t higher_task_woken = pdFALSE;
            if(xQueueSendFromISR(rx_queue,&packet,&higher_task_woken) != pdTRUE){
                return false;
            }
            return higher_task_woken == pdTRUE;
        }
    }
    return false;
}

bool twai_read(TWAI_Frame *_frame){
    if (_frame == NULL || rx_queue == NULL){
        return false;
    }
    return xQueueReceive(rx_queue,_frame,0)==pdTRUE;//ここでキューをフレームに代入　3つめの引数にpdMS_TO_TICKS(portMAX_DELAY)を入れると受信するまで待機、0にすると受信しなければそのまま無視する
}

void twai_send_uint8_t(int id,bool if_29bit,uint8_t *send_data,int data_size){
    twai_frame_t tx_frame;
    tx_frame.header.id=id;
    tx_frame.header.ide=if_29bit;
    tx_frame.buffer=send_data;
    tx_frame.buffer_len=data_size;
    if (node_hdl == NULL ||
        send_data == NULL ||
        data_size < 0 ||
        data_size > 8) {
        return;
    }
    ESP_ERROR_CHECK(//実際送信するのはここ
        twai_node_transmit(node_hdl, &tx_frame, 0)
    );
    //
    ESP_ERROR_CHECK(
        twai_node_transmit_wait_all_done(node_hdl, -1)
    );
}

void twai_stop(void){
    if (node_hdl != NULL)
    {
        twai_node_disable(node_hdl);
        twai_node_delete(node_hdl);

        node_hdl = NULL;
    }

    if (rx_queue != NULL)
    {
        vQueueDelete(rx_queue);
        rx_queue = NULL;
    }
}

bool twai_setup(gpio_num_t tx,gpio_num_t rx,int bit_rate,int tx_queue_depth,uint8_t data_type){
    type=data_type;
    rx_queue = xQueueCreate(16, sizeof(TWAI_Frame));//16こデータを保存できるキューを作成
    if (rx_queue == NULL){return false;}
    twai_onchip_node_config_t config = {};
    config.io_cfg.rx=rx;
    config.io_cfg.tx=tx;
    config.bit_timing.bitrate=bit_rate;
    config.tx_queue_depth=tx_queue_depth;
    if(twai_new_node_onchip(&config, &node_hdl) != ESP_OK){
        vQueueDelete(rx_queue);
        rx_queue = NULL;
        return false;
    }
    twai_event_callbacks_t callbacks={.on_rx_done=twai_read_uint8_t};
    if(type==set_uint8_t){
        callbacks.on_rx_done = twai_read_uint8_t;
    }else{
        return false;
    }

    //コールバックの登録　できなかった場合　twai、キューを削除
    if(twai_node_register_event_callbacks(node_hdl,&callbacks,NULL) != ESP_OK){
        twai_node_delete(node_hdl);
        node_hdl = NULL;

        vQueueDelete(rx_queue);
        rx_queue = NULL;
        return false;
    }

    //twaiコントローラーを有効化 からの通信開始
    //通信開始できなかった場合　twai、キューを削除
    if(twai_node_enable(node_hdl) != ESP_OK){
        twai_node_delete(node_hdl);
        node_hdl = NULL;

        vQueueDelete(rx_queue);
        rx_queue = NULL;
        return false;
    }
    return true;
};