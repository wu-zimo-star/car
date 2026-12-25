//
// Created by zimo-wu on 2026/12/24.
//

#ifndef CAR_ATTITUDE_H
#define CAR_ATTITUDE_H

void attitude_init(void);
void attitude_update(float dt);
float attitude_last_angle(void);
float attitude_gyro_angle(void);

#endif //CAR_ATTITUDE_H
