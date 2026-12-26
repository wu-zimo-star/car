//
// Created by zimo-wu on 2026/12/25.
//

#ifndef CAR_CONTROL_C_H
#define CAR_CONTROL_C_H
float balance_control(float dt);
float control_target_angle(void);
void control_set_target_speed(float v);
float control_upright_angle(void);
void control_set_turn(float t);
float control_get_turn(void);
void control_stop(void);
#endif //CAR_CONTROL_C_H
