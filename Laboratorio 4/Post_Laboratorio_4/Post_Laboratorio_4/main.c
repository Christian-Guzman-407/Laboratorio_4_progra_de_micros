/*
 * Post_Laboratorio_4.c
 *
 * Created: 14/04/2026 11:21:59 a. m.
 * Author : Christian
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000
#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#define TCNTC0_value 100
uint8_t contador = 0;
uint8_t counter = 0;
volatile uint8_t vigilante = 0;
uint8_t display = 0;
volatile uint8_t decidir_PNP = 0;
const uint8_t Tablita[16]={
	0xC0,
	0xF9,
	0xA4,
	0xB0,
	0x99,
	0x92,
	0x82,
	0xF8,
	0x80,
	0x98,
	0x88,
	0x83,
	0xC6,
	0xA1,
	0x86,
	0x8E
	};
/****************************************/
// Function prototypes
void setup();
void initADC();
void incrementar();
void decrementar();
uint16_t Batman();
void alarma();
/****************************************/
// Main Function
int	main(void)
{
	cli();
	setup();
	initADC();
	// Iniciar ADC y habilitar interrupciones
	ADCSRA	|= (1<<ADSC);
	// Interrupción por overflow del timer0
	TIMSK0	|= (1<<TOIE0);
	sei();
	while (1)
	{
		// Darle valores al display
		display = Batman() >> 2;
		if (vigilante)
		{
			incrementar();
			decrementar();
			vigilante = 0;
		}
		alarma();
		PORTD = contador;
	}
}
/****************************************/
// NON-Interrupt subroutines
void initTMR0()
{
	// Configurar en modo normal
	TCCR0A	&= ~((1<<WGM01) | (1<<WGM00));
	TCCR0B	&= ~((1<<WGM02));
	// Configurar prescaler_timer0 = 64
	TCCR0B	&= ~(1<<CS02);
	TCCR0B	|= ((1<<CS01) | (1<<CS00));
	// Iniciar TCNT0
	TCNT0	= TCNTC0_value;
}
void setup()
{
	// Prescaler_CPU = 16MHz -> F_cpu = 1MHz
	//CLKPR	= (1<<CLKPCE);
	//CLKPR	= (1<<CLKPS2);
	// Configurar salidas (DDRD)
	UCSR0B	= 0x00;	// Apagar PD0 y PD1
	DDRD	= 0xFF;	// Todo el puerto D como salida
	PORTD	= 0x00;	// Todo el puerto D apagado
	
	DDRC |= (1<<PC4) | (1<<PC5) | (1<<PC0) | (1<<PC1); // salidas
	DDRC &= ~((1<<PC2) | (1<<PC3)); // entradas
	
	PORTC |= (1<<PC2) | (1<<PC3); // pull-up botones
	PORTC &= ~((1<<PC4) | (1<<PC5) | (1<<PC0) | (1<<PC1));
	
	DDRB	= 0xFF;
	PORTB	= 0x00;
	
	initTMR0();
}
void initADC()
{
	// Borrar ADMUX
	ADMUX	= 0;
	// Vref = AVcc; Justificación a la izquierda; ADC = ADC6
	ADMUX	|=	(1<<REFS0) | (1<<MUX2) | (1<<MUX1);
	// Borrar ADCSRA
	ADCSRA	= 0;
	// Habilitar ADC y Prescaler = 128
	ADCSRA	|= (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}
void incrementar(void)
{
	if (!(PINC & (1<<PC2))) // Si el botón incremento está presionado
	{
		vigilante = 0; // Antirebote
		while (!vigilante)
		{
			if (!(PINC & (1<<PC2))) // Si aún sigue presionado
			{
				contador ++;
				while (!(PINC & (1<<PC2))); // Espera a que el boton se suelte
			}
		}
	}
}
void decrementar(void)
{
	if (!(PINC & (1<<PC3))) // Si el botón decremento está presionado
	{
		vigilante = 0; // Antirebote
		while (!vigilante)
		{
			if (!(PINC & (1<<PC3))) // Si aún sigue presionado
			{
				contador --;
				while (!(PINC & (1<<PC3))); // Espera a que el boton se suelte
			}
		}
	}
}
uint16_t Batman(void)
{
	ADCSRA	|= (1<<ADSC);
	while (ADCSRA & (1<<ADSC));
	return ADC;
}
void llama_tablita()
{
	// Multiplexado de los displays
	uint8_t bajo_display = display & 0x0F;
	uint8_t alto_display = (display>>4) & 0x0F;
	uint8_t valor_display;
	
	if (decidir_PNP == 0) // Display 1
	{
		PORTC &= ~(1<<PC4); // Encender
		PORTC |= (1<<PC5); // Apagar
		
		valor_display = Tablita[alto_display];
		decidir_PNP = 1;
	}
	else // Display 2
	{
		PORTC &= ~(1<<PC5); // Encender
		PORTC |= (1<<PC4); // Apagar
		
		valor_display = Tablita[bajo_display];
		decidir_PNP = 0;
	}
	
	// Mostrar display
	PORTB = (PORTB & 0xE0) | (valor_display & 0x1F);
	if (valor_display & (1<<5))
	{
		PORTC |= (1<<PC0);
	}
	else
	{
		PORTC &= ~(1<<PC0);
	}
	if (valor_display & (1<<6))
	{
		PORTC |= (1<<PC1);
	}
	else
	{
		PORTC &= ~(1<<PC1);
	}
}
void alarma()
{
	if (display > contador)
	{
		PORTB |= (1<<PB5);
	}
	else
	{
		PORTB &= ~(1<<PB5);
	}
}
/****************************************/
// Interrupt routines
ISR(TIMER0_OVF_vect)
{
	TCNT0	= TCNTC0_value;
	counter++;
	if (counter == 50)
	{
		vigilante = 1;
		counter = 0;
	}
	llama_tablita();
}