#include "potytime.h"


// ADC
void ADC_Init(void)
{
	// Referencia AVcc
	ADMUX = (1 << REFS0);

	// Habilitar ADC + prescaler 128
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t ADC_Read(uint8_t canal)
{
	canal &= 0x07;
	ADMUX = (ADMUX & 0xF8) | canal;

	// lectura dummy
	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC));

	// lectura real
	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC));

	return ADC;
}

// Timer1 -> Servo 1 en D9


void PWM1_Init(void)
{
	// PB1 = D9 como salida
	DDRB |= (1 << DDB1);

	TCCR1A = 0;
	TCCR1B = 0;

	// Fast PWM, TOP = ICR1
	TCCR1A |= (1 << COM1A1);
	TCCR1A |= (1 << WGM11);
	TCCR1B |= (1 << WGM13) | (1 << WGM12);

	// Prescaler 8
	TCCR1B |= (1 << CS11);

	// 20 ms -> 50 Hz
	ICR1 = 39999;

	// Centro inicial
	OCR1A = 3000;
}

void PWM1_SetServoA(uint16_t valor)
{
	OCR1A = valor;
}


// Timer2 -> Servo 2 en D11

void PWM2_Init(void)
{
	// PB3 = D11 como salida
	DDRB |= (1 << DDB3);

	TCCR2A = 0;
	TCCR2B = 0;

	// Fast PWM, salida no invertida en OC2A
	TCCR2A |= (1 << COM2A1);
	TCCR2A |= (1 << WGM20) | (1 << WGM21);

	// Prescaler 1024
	TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20);

	// Valor inicial aproximado al centro
	OCR2A = 23;
}

void PWM2_SetServo2(uint8_t valor)
{
	OCR2A = valor;
}


// PWM LED (Timer0)

void PWM0_Init(void)
{
	// PD6 (D6) como salida
	DDRD |= (1 << DDD6);

	// Fast PWM
	TCCR0A = (1 << WGM00) | (1 << WGM01);

	// No invertido
	TCCR0A |= (1 << COM0A1);

	// Prescaler 64
	TCCR0B = (1 << CS01) | (1 << CS00);
}

void PWM0_SetDuty(uint8_t duty)
{
	OCR0A = duty;
}