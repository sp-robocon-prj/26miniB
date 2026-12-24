#ifndef TWAI_H
#define TWAI_H

#include "esp_twai.h"
#include "esp_err.h"
#include "esp_twai_onchip.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#define set_uint8_t 1
#ifdef __cplusplus
extern "C" {
#endif
typedef struct TWAI_Frame{
    uint32_t id;
    uint8_t len;
    bool extended;
    uint8_t data[8];
} TWAI_Frame;

bool twai_setup(gpio_num_t tx,gpio_num_t rx,int bit_rate,int tx_queue_depth,uint8_t data_type);

void twai_send(int id,bool if_29bit,uint8_t *send_data,int data_size);

bool twai_read(TWAI_Frame *_frame);

void twai_stop();
#ifdef __cplusplus
}
#endif

#endif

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