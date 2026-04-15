/*
 * Pre_Lab_4_C.c
 *
 * Created: 5/04/2026 12:37:04 p. m.
 * Author : Christian
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000
#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <util/delay.h>
uint8_t contador = 0;
/****************************************/
// Function prototypes
void setup();
//void initADC();
void incrementar();
void decrementar();
/****************************************/
// Main Function
int	main(void)
{
	cli();
	setup();
	//initADC();
	//// Iniciar ADC y habilitar interrupciones
	//ADCSRA	|= (1<<ADSC) | (1<<ADIE);
	//TIMSK1	|= (1<<TOIE1);
	//sei();
	while (1)
	{
		incrementar();
		decrementar();
		PORTD = contador;
	}
}
/****************************************/
// NON-Interrupt subroutines
void setup()
{
	// Prescaler_CPU = 16MHz -> F_cpu = 1MHz
	//CLKPR	= (1<<CLKPCE);
	//CLKPR	= (1<<CLKPS2);
	// Configurar salidas (DDRD)
	DDRD	= 0xFF;	// Todo el puerto D como salida
	PORTD	= 0x00;	// Todo el puerto D apagado
	UCSR0B	= 0x00;	// Apagar PD0 y PD1
	
	DDRC	&= ~((1<<PC2) | (1<<PC3));
	PORTC	|= (1<<PC2) | (1<<PC3);
	
}
void incrementar(void)
{
	if (!(PINC & (1<<PC2))) // Si el botón incremento está presionado
	{
		_delay_ms(50); // Antirebote
		if (!(PINC & (1<<PC2))) // Si aún sigue presionado
		{
			contador ++;
			while (!(PINC & (1<<PC2))); // Espera a que el boton se suelte
		}
	}
}
void decrementar(void)
{
	if (!(PINC & (1<<PC3))) // Si el botón decremento está presionado
	{
		_delay_ms(50); // Antirebote
		if (!(PINC & (1<<PC3))) // Si aún sigue presionado
		{
			contador --;
			while (!(PINC & (1<<PC3))); // Espera a que el boton se suelte
		}
	}
}
//void initADC()
//{
//	// Borrar ADMUX
//	ADMUX	= 0;
//	// Vref = AVcc; Justificación a la izquierda; ADC = ADC6
//	ADMUX	|=	(1<<REFS0) | (1<<ADLAR) | (1<<MUX2) | (1<<MUX1);
//	// Borrar ADCSRA
//	ADCSRA	= 0;
//	// Habilitar ADC y Prescaler = 8 -> 1MHz / 8 = 125kHz
//	ADCSRA	|= (1<<ADEN) | (1<<ADPS1) | (1<<ADPS0);
//}
/****************************************/
// Interrupt routines
//ISR(ADC_vect)
//{
//	PORTD	= ADCH;
//	//ADCSRA	|= (1<<ADSC);
//}