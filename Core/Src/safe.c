//
// Created by zimo-wu on 2026/12/25.
//
#include "safe.h"
#include "attitude.h"
#include "control.h"
#include "main.h"
#include <math.h>

#define safe_arm_angle   10.0f
#define safe_stop_angle  30.0f

static int safe = 0;              /* 0 = 不输出，1 = 允许输出 */
static int last_btn = 1;          /* 上一次按键电平 */
static uint32_t last_press_ms = 0;/* 上次按键时间，用来消抖 */

void safety_init(void)
{
    safe = 0;                                        /* 上电默认不允许输出 */
    last_btn = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);  /* SW1 在 PB5 */
    last_press_ms = 0;
}

void safety_update(void)
{
    float err = fabsf(attitude_last_angle() - control_upright_angle());
    int btn = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);
    uint32_t now = HAL_GetTick();

    /* 按下瞬间：高→低，且距离上次按键 >200ms（消抖） */
    if (last_btn == 1 && btn == 0 && (now - last_press_ms) > 200) {
        last_press_ms = now;

        if (safe) {
            safe = 0;                    /* 再按一次：停止 */
        } else if (err < safe_arm_angle) {
            safe = 1;                    /* 扶正后按：启动 */
        }
    }
    last_btn = btn;

    /* 倒了：自动停止，必须重新按按钮 */
    if (safe && err > safe_stop_angle) {
        safe = 0;
    }
}

int safety_ok(void)
{
    return safe;
}

void safety_disarm(void)
{
    safe = 0;
}
