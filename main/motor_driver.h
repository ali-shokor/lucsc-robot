#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <stdint.h>

void motor_init(void);

void move_forward(uint8_t speed);
void move_backward(uint8_t speed);
void turn_left(uint8_t speed);
void turn_right(uint8_t speed);
void spin_left(uint8_t speed);
void spin_right(uint8_t speed);
void stop_motors(void);

#endif
