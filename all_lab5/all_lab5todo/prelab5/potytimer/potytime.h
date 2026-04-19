#ifndef POTYTIME_H_
#define POTYTIME_H_

#include <avr/io.h>

// ADC
void ADC_Init(void);
uint16_t ADC_Read(uint8_t canal);

// Servo con Timer1 -> D9
void PWM1_Init(void);
void PWM1_SetServoA(uint16_t valor);

// Servo con Timer2 -> D11
void PWM2_Init(void);
void PWM2_SetServo2(uint8_t valor);

// LED PWM (Timer0)
void PWM0_Init(void);
void PWM0_SetDuty(uint8_t duty);

#endif