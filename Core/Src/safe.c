//
// Created by zimo-wu on 2026/12/25.
//
#include "safe.h"
#include "attitude.h"
#include "control.h"
#include <math.h>

#define safe_arm_angle 10.0f
#define safe_stop_angle 30.0f

static int safe=0;

void safety_init(void) {
     safe=0;
}
void safety_update(void) {
    float err=fabsf(attitude_last_angle()-control_upright_angle());
    if (safe) {
        if (err>safe_stop_angle)safe=0;//超过断电
    }else {
            if (err<safe_arm_angle)safe=1;//扶正通电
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