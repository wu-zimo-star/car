//
// Created by zimo-wu on 2026/12/24.
//
#include "attitude.h"
#include "bmi088.h"
#include "main.h"
#include <math.h>
#define ACC_SENS   10920.0f
#define GYRO_SENS  16.384f

static float angle = 0.0f;
static float gyro_clean = 0.0f;
static float gyro_bias = 0.0f;

void attitude_init(void) {
    float sum=0.0f;
    for (int i=0;i<200;i++) {
        sum+=(float)bmi088_gyro_axis(0x04)/GYRO_SENS;
        HAL_Delay(1);
    }
    gyro_bias = sum/200.0f;
    float ax=(float)bmi088_acc_axis(0x12)/ACC_SENS;
    float az=(float)bmi088_acc_axis(0x16)/ACC_SENS;
    angle = -atan2f(ax,az)*57.29578f;
    gyro_clean=0.0f;
}
void attitude_update(float dt) {
    float ax=(float)bmi088_acc_axis(0x12)/ACC_SENS;
    float az=(float)bmi088_acc_axis(0x16)/ACC_SENS;
    float g=(float)bmi088_gyro_axis(0x04)/GYRO_SENS-gyro_bias;
    float acc_angle= -atan2f(ax,az)*57.29578f;
    angle=0.9f*(angle+g*dt)+0.1f*acc_angle;
    gyro_clean=g;
}
float attitude_last_angle(void) {
    return angle;
}

float attitude_gyro_angle(void) {
    return gyro_clean;
}
