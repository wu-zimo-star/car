//
// Created by zimo-wu on 2026/12/25.
//
#include "control.h"
#include "attitude.h"
#include "encoder.h"
//数据均为参考
#define BAL_TARGET   0.2f    /* 屏幕上的 ANG 值 */
#define BAL_KP       5.0f    /* 保守 */
#define BAL_KD       0.3f
//以下注释单位
#define SPEED_KP        1.0f    /* 度 / (圈/秒) */
#define SPEED_KI        0.2f    /* 度 / ((圈/秒)·秒) */
#define SPEED_OUT_MAX   10.0f   /* 限幅（度） */

static float speed_integral = 0.0f;
static float target_speed = 0.0f;  /* 目标速度，以后由蓝牙设置 */
static float target_angle = BAL_TARGET;


void control_set_target_speed(float v)//用于蓝牙输入
{
    target_speed = v;
}

float control_target_angle(void)//目标的角度
{
    return target_angle;
}
float balance_control(float dt)
{
    float angle = attitude_last_angle();
    float gyro  = attitude_gyro_angle();
    float actual_speed=(encoder_left_speed()+encoder_right_speed())*0.5f;
    float error=target_speed-actual_speed;
//下面是计算I
    speed_integral+=SPEED_KI*error*dt;
    if (speed_integral >  SPEED_OUT_MAX) speed_integral =  SPEED_OUT_MAX;
    if (speed_integral < -SPEED_OUT_MAX) speed_integral = -SPEED_OUT_MAX;
//PI速度环的控制
    float speed_out = SPEED_KP * error + speed_integral;
    if (speed_out >  SPEED_OUT_MAX) speed_out =  SPEED_OUT_MAX;
    if (speed_out < -SPEED_OUT_MAX) speed_out = -SPEED_OUT_MAX;

    target_angle=BAL_TARGET+speed_out;
    float out = BAL_KP * (angle -target_angle) + BAL_KD * gyro;

    if (out > 100.0f)  out = 100.0f;
    if (out < -100.0f) out = -100.0f;

    return out;
}
float control_upright_angle(void)
{
    return BAL_TARGET;
}