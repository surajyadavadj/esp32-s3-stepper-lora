#ifndef STEPPER_H
#define STEPPER_H

void stepper_init();
void stepper_rotate(int steps, int dir , int speed_us);

#endif