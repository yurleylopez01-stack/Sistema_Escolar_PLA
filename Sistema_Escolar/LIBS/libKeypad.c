#include "libKeypad.h"

// Teclas del keypad
const char keys[4][4] = {
	{'7', '8', '9', 'A'},
	{'4', '5', '6', 'B'},
	{'1', '2', '3', 'C'},
	{'*', '0', '#', 'D'}
};

void keypad_init(void) {
	// Se define las filas como salidas
	KEYPAD_DDR |= (1<<R1) | (1<<R2) | (1<<R3) | (1<<R4);
	
	// Se define las columnas como salidas
	KEYPAD_DDR &= ~((1<<C1) | (1<<C2) | (1<<C3) | (1<<C4));
	
	// Para definir en estado activo las filas y activar las resistencia pull-up internas de las columnas
	KEYPAD_PORT = 0xFF;
}

char keypad_get_key(void) {
	
	for (int i = 0; i < 4; i++) {
		KEYPAD_PORT |= (1<<R1) | (1<<R2) | (1<<R3) | (1<<R4);
		// se comprube fila por fila
		KEYPAD_PORT &= ~(1 << i);
		_delay_us(10);

		for (int j = 0; j < 4; j++) {
			//se comprueba columna por columna
			if (!(KEYPAD_PIN & (1 << (j + 4)))) {	//se verifica si hay algun boton presionado
				while (!(KEYPAD_PIN & (1 << (j + 4)))); //se evita rebotes
				return keys[i][j]; //se retorna el valor selecionado
			}
		}
	}
	return '\n'; //en caso de presionar ningun valor
}