//
// Created by zimo-wu on 2026/12/17.
//
#include "motor.h"
#include "tim.h"

#define PWM_MAX 100

static void motor_drive(int speed,uint32_t ch1,uint32_t ch2) {
    if (speed > 0) {
        __HAL_TIM_SET_COMPARE(&htim4, ch1,speed);
        __HAL_TIM_SET_COMPARE(&htim4,ch2,0);
    }else if (speed < 0) {
        __HAL_TIM_SET_COMPARE(&htim4, ch1,0);
        __HAL_TIM_SET_COMPARE(&htim4,ch2 ,-speed);
    }else {
        __HAL_TIM_SET_COMPARE(&htim4, ch1,0);
        __HAL_TIM_SET_COMPARE(&htim4, ch2,0);
    }
}
void motor_init(void) {
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);

    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, 0);
}


void motor_set(int left,int right) {
   motor_drive(left,TIM_CHANNEL_1,TIM_CHANNEL_2);
    motor_drive(right,TIM_CHANNEL_3,TIM_CHANNEL_4 );

}
void motor_stop(void) {
   motor_set(0,0);
}
void motor_brake(void) {
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, PWM_MAX);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, PWM_MAX);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, PWM_MAX);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, PWM_MAX);
}
