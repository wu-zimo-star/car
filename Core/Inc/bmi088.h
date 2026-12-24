//
// Created by zimo-wu on 2026/12/20.
//

#ifndef CAR_BMI088_H
#define CAR_BMI088_H
#include<stdint.h>
 uint8_t bmi088_acc_id(void);
 uint8_t bmi088_gyro_id(void);

void bmi088_acc_init(void);
int16_t bmi088_acc_axis(uint8_t lsb_reg);
uint8_t bmi088_acc_reg(uint8_t reg);
void bmi088_gyro_init(void);
int16_t bmi088_gyro_axis(uint8_t lsb_reg);
#endif //CAR_BMI088_H