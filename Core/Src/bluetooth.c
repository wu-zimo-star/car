//
// Created by zimo-wu on 2026/12/25.
//
#include "bluetooth.h"
#include "usart.h"
#include "control.h"
#include <stdlib.h>
#include <string.h>

#define BT_LINE_MAX  32     //最长32字符
#define BT_TIMEOUT_MS 1000   // 1 秒时限
#define BT_MAX_SPEED 3.0f   // 目标速度最多 3 圈/秒

static uint8_t rx_byte;    //装1字节的载体
static char line[BT_LINE_MAX];  //存一整行命令
static uint8_t line_len = 0;   //当前字符数

static volatile uint32_t last_cmd_ms = 0;//开始时间
static volatile uint8_t ack_pending = 0;//发送字符判断，1表示ok，0不发送，volatile表示变量随时会被修改

static void bt_parse(char *s)
{
    while (*s == ' ' || *s == '\t') s++;//读到空格直接移动
    if (*s == '\0') return;//空行直接整行返回

    if (*s == 'V' || *s == 'v') {
        char *end;
        float v = strtof(s + 1, &end);//移动指针，从v之后开始读取速度
        if (end == s + 1) return;            //V 后面没有数字

        if (v >  BT_MAX_SPEED) v =  BT_MAX_SPEED;//超过最大直接按照最大速度
        if (v < -BT_MAX_SPEED) v = -BT_MAX_SPEED;

        control_set_target_speed(v);//用于蓝牙输出
        last_cmd_ms = HAL_GetTick();//得到此刻的计算时间
        ack_pending = 1;//完成输出OK
    } else if (*s == 'T' || *s == 't') {
        char *end;
        float t = strtof(s + 1, &end);
        if (end == s + 1) return;            /* T 后面没有数字 */
        control_set_turn(t);
        last_cmd_ms = HAL_GetTick();
        ack_pending = 1;
    } else if (*s == 'S' || *s == 's') {
        control_stop();                      /* ← 原先是 control_set_target_speed(0) */
        last_cmd_ms = HAL_GetTick();
        ack_pending = 1;
    }
    else if (*s == 'S' || *s == 's') {
        control_set_target_speed(0.0f);//stop指令直接停止
        last_cmd_ms = HAL_GetTick();
        ack_pending = 1;
    }
}

void bluetooth_init(void)//蓝牙开启的初始化
{
    line_len = 0;
    last_cmd_ms = HAL_GetTick();
    ack_pending = 0;
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);//初始化中断，每收到一个字节进这里
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)//中断回调
{
    if (huart->Instance == USART2) {//确定这是蓝牙模块的字段
        char c = (char)rx_byte;

        if (c == '\n' || c == '\r') {
            if (line_len > 0) {
                line[line_len] = '\0';//读完结束再进行发送
                bt_parse(line);
                line_len = 0;
            }
        }
        else if (line_len < BT_LINE_MAX - 1) {
            line[line_len++] = c;
        } else {
            line_len = 0;        //行太长，丢弃
        }

        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}

void bluetooth_update(void)
{
    //回复 OK 给手机（在主循环里发，不在中断里发）
    if (ack_pending) {
        ack_pending = 0;
        HAL_UART_Transmit(&huart2, (uint8_t *)"OK\r\n", 4, 20);
    }
    // 超时保护：1 秒没收到有效命令，目标速度归 0
    if ((uint32_t)(HAL_GetTick() - last_cmd_ms) > BT_TIMEOUT_MS) {
        control_stop();
    }
}