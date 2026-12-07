#ifndef PWM_H
#define PWM_H

#include "pindefs.h"

void initialize_pwm_gpio_pins(void);
void pwm_gpio_configuration(void);
void pwm_motor_forward(float duty_cycle);
void pwm_motor_backward(float duty_cycle);

#endif
