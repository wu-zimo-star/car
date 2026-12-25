//
// Created by zimo-wu on 2026/12/25.
//
#include "control.h"
#include "attitude.h"

#define BAL_TARGET   3.1f    /* 屏幕上的 ANG 值 */
#define BAL_KP       5.0f    /* 保守 */
#define BAL_KD       0.3f

float balance_control(void)
{
    float angle = attitude_last_angle();
    float gyro  = attitude_gyro_angle();

    float out = BAL_KP * (angle - BAL_TARGET) + BAL_KD * gyro;

    if (out > 100.0f)  out = 100.0f;
    if (out < -100.0f) out = -100.0f;

    return out;
}