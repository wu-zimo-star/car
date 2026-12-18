//
// Created by zimo-wu on 2026/12/18.
//
#include "encoder.h"
#include "tim.h"

#define PPR 11 /*11线编码器*/
#define GEAR 10/*减速比*/
#define MULT 2/*2倍频*/
#define CPR (PPR*GEAR*MULT)

static int16_t last_l;
static int16_t last_r;
static float   speed_l = 0.0f;
static float   speed_r = 0.0f;

void encoder_init() {
    HAL_TIM_Encoder_Start(&htim2,TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
    last_l = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);/*防止初始化已有的计数*/
    last_r = (int16_t)__HAL_TIM_GET_COUNTER(&htim3);
    speed_l = 0.0f;
    speed_r = 0.0f;
}
void encoder_update(float dt) {
    int16_t l=__HAL_TIM_GET_COUNTER(&htim2);
    int16_t r=__HAL_TIM_GET_COUNTER(&htim3);
    int16_t new_l=l-last_l;
    int16_t new_r=r-last_r;
    last_l=l;
    last_r=r;
    speed_l=(float)new_l/(float)CPR/dt;
    speed_r=(float)new_r/(float)CPR/dt;
}
float encoder_left_speed(void)
{
    return speed_l;
}

float encoder_right_speed(void)
{
    return speed_r;
}