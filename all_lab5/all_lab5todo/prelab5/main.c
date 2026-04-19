#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "potytimer/potytime.h"

int main(void)
{
	uint16_t adc1, adc2, adc3;
	uint16_t servo1;
	uint8_t servo2;
	uint8_t led;

	ADC_Init();
	PWM1_Init();
	PWM2_Init();
	PWM0_Init();
      // 0 - 255

	

	while (1)
	{
		// Leer potenciómetros
		adc1 = ADC_Read(0);   // A0 -> Timer1 / D9
		adc2 = ADC_Read(1);   // A1 -> Timer2 / D11
		adc3 = ADC_Read(2);   // A2

		// Servo 1 con Timer1
		// 1 ms a 2 ms -> 2000 a 4000
		servo1 = 2000 + ((uint32_t)adc1 * 2000) / 1023;

		// Servo 2 con Timer2
		// Aproximado: 16 a 31
		servo2 = 16 + ((uint32_t)adc2 * 15) / 1023;
		
		
		led = adc3 / 4;

		PWM1_SetServoA(servo1);
		PWM2_SetServo2(servo2);
		PWM0_SetDuty(led);
		
		

		_delay_ms(5);
	}
}