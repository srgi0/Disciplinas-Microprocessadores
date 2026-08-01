#ifndef PWM_H
#define	PWM_H

#include <xc.h>

void set_pwm1_duty_percent (unsigned char percent);
void set_pwm2_duty_percent (unsigned char percent);
void set_pwm1_duty_raw (unsigned int raw_input);
void set_pwm2_duty_raw (unsigned int raw_input);



#endif	/* PWM_H */