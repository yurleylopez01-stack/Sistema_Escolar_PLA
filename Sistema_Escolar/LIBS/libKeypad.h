#ifndef LIBKEYPAD_H_
#define LIBKEYPAD_H_

#define F_CPU 20000000
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
//#include <stdarg.h>

//Se define el puerto donde se localiza el keypad
#define KEYPAD_DDR   DDRB
#define KEYPAD_PORT  PORTB
#define KEYPAD_PIN   PINB

//Se define cuales son los pines correspondiente a las filas (salida)
#define R1 0
#define R2 1
#define R3 2
#define R4 3

//Se define cuales son los pines correspondientes a las columnas (entrada)
#define C1 4
#define C2 5
#define C3 6
#define C4 7

//funciones 
void keypad_init(void); //para inicializar el keypad
char keypad_get_key(void); // para identificar tecla presionada
#endif /* LIBKEYPAD_H_ */