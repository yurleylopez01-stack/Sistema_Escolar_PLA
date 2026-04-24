/*
 * Sistema_Escolar.c
 *
 * Created: 4/22/2026 1:53:13 PM
 * Author : Elian
 */ 
#define F_CPU 20000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "LIBS/LCD_LIB.h"
#include "LIBS/libKeypad.h"
#include "hal/adc.h"

#define BUZZER      2
#define Led         3


int alarma[6]={380, 8, 55, 2, 15, 3};

char menuPPL[4][11]={"Manual    ","Automatico","Sensores  "};
char menuManual[3][12]={"Activar   ","Desactivar", "Atras      "};
char menuAuto[4][12]={"Activar   ","Desactivar", "Atras      ","Configurar "};	
char menuConfi[7][20]={"Hora de inicio     ",
	                   "Numero de Horas    ",
	                   "Duracion Hora      ",
					   "Numero de descansos",
					   "Duracion descanso  ",
					   "Hora de descanso   ",
					   "Atras              "};

	
enum{
	menu_ppl,
	menu_manual,
	menu_auto,
	menu_sensores,
	menu_confi
};

enum{
	manual,
	automatico,
	sensores
};

enum{
	act,
	desact,
	backMenu,
	configurar
};

enum{
	hora_inicio,
	N_horas,
	D_horas,
	N_descanso,
	D_descanso,
	Hora_Descanso,
	backConfi
};

void MenuPpal();
void MenuManual();
void MenuAuto();
void MenuSenso();
void MenuConfig();
void selKeypad();
void asignarValor();
void alarmaact();
void actBUZZER();
void desactBUZZER();
void LedOn();
void LedOff();
void esperarMinutos(int minutos);

int opcion=0, op_menu=menu_ppl;
char valor;
int conver, horas=0, min=0;
float luz, temp;

int main(void)
{
	
	hal_adc_config_t adc_cfg;
	
	adc_cfg.reference = HAL_ADC_REF_AVCC;
	adc_cfg.vref_mv   = 5000U;
	adc_cfg.prescaler = HAL_ADC_PRESCALER_128;
	adc_cfg.use_irq   = HAL_ADC_MODE_POLLING;
	
	HAL_ADC_Init(&adc_cfg);

	
    GPIO_PIN_MODE_PORTC(BUZZER, OUTPUT);
	GPIO_PIN_MODE_PORTC(Led, OUTPUT);
	lcd_init();
	keypad_init();
	
	lcd_disable_cursor();
	lcd_disable_blink();
	
    while (1) 
    {
		
		/*GPIO_WRITE_PORTC(BUZZER, LOW);
		_delay_ms(500);
		GPIO_WRITE_PORTC(BUZZER, HIGH);
		_delay_ms(500);*/
		switch(op_menu){
			case menu_ppl: MenuPpal(); break;
			case menu_manual: MenuManual(); break;
			case menu_auto: MenuAuto(); break;
			case menu_sensores: MenuSenso(); break;
			case menu_confi: MenuConfig(); break;
		}
	
    }
	
}



void MenuPpal(){
	selKeypad();
	lcd_set_cursor(1,1);
	lcd_puts("    MENU PPAL    ");
	lcd_set_cursor(2,1);
	lcd_puts( menuPPL[opcion] );
	if( valor == '#' ){
		opcion++;
		if(opcion>sensores) opcion=manual;
		
	}
	if( valor == '*' ){
		opcion--;
		if(opcion<manual) opcion=sensores;
		
	}
	if( valor == '0' ){
		switch(opcion){
			case manual:   lcd_clear();
			opcion = act;
			op_menu = menu_manual;
			break;
			case automatico: lcd_clear();
			opcion = configurar;
			op_menu=menu_auto;
			break;
			case sensores: lcd_clear();
			op_menu=menu_sensores;
			break;
		}
		
	}
}

void MenuManual(){
	selKeypad();
	
	lcd_set_cursor(1,1);
	lcd_puts("    MENU MANUAL    ");
	lcd_set_cursor(2,1);
	lcd_puts( menuManual[opcion] );
	
	if(valor == '#' ){
		opcion++;
		if(opcion>backMenu) opcion = act;
	}
	if( valor == '*' ){
		opcion--;
		if(opcion<act) opcion=backMenu;
	}
	if( valor == '0'){
		switch(opcion){
			case act:   actBUZZER(); break;
			case desact:  desactBUZZER();break;
			case backMenu: lcd_clear();
			opcion=manual;
			op_menu=menu_ppl;
			break;
			case configurar: lcd_clear();
			op_menu=menu_confi;
			break;
		}
	}
}

void MenuAuto(){
	selKeypad();
	
	lcd_set_cursor(1,1);
	lcd_puts("    MENU AUTOMATICO    ");
	lcd_set_cursor(2,1);
	lcd_puts( menuAuto[opcion] );
	
	if(valor == '#' ){
		opcion++;
		if(opcion>configurar) opcion = act;
	}
	if( valor == '*' ){
		opcion--;
		if(opcion<act) opcion=configurar;
	}
	if( valor == '0'){
		switch(opcion){
			case act:   alarmaact(); break;
			case desact:  LedOff();break;
			case configurar: lcd_clear();
			op_menu=menu_confi;
			break;
			case backMenu: lcd_clear();
			opcion=automatico;
			op_menu=menu_ppl;
			break;
		}
	}
}

void MenuSenso(){
	HAL_ADC_Read(0, &conver);
	HAL_ADC_Read(1, &conver);
	temp = HAL_ADC_Map(conver, 0, 306, 0, 150);
	luz = HAL_ADC_Map(conver, 0, 512, 0, 150);
	lcd_set_cursor(1,1);
	lcd_puts("    MENU MANUAL    ");
	lcd_set_cursor(2,1);
	lcd_printf("TEMP: %4.1f v", temp);
	
	lcd_set_cursor(1,22);
	lcd_printf("LUZ: %4.1f v", luz);
	
	selKeypad();
	
	if(valor == 'A'){
		lcd_clear();
		opcion=sensores;
		op_menu=menu_ppl;
	}
}

void MenuConfig(){
	selKeypad();
	
	lcd_set_cursor(1,1);
	lcd_puts(" MENU CONFIGURACION  ");
	lcd_set_cursor(2,1);
	lcd_puts( menuConfi[opcion] );
	
	if(valor == '#' ){
		opcion++;
		if(opcion>backConfi) opcion = hora_inicio;
	}
	if( valor == '*' ){
		opcion--;
		if(opcion<hora_inicio) opcion=backConfi;
	}
	if( valor == '0'){
		switch(opcion){
		    case hora_inicio: asignarValor()  ; break;
			case  N_horas:  asignarValor()  ; break;
			case D_horas:  asignarValor()  ; break;
			case N_descanso: asignarValor() ; break;
			case D_descanso: asignarValor(); break;
			case Hora_Descanso: asignarValor(); break;
			case backConfi: lcd_clear();
			opcion=configurar;
			op_menu=menu_auto;
			break;
		}
	}
}

void selKeypad(){
	valor = keypad_get_key();
}

void asignarValor()
{
	char salir = 0;
	char buffer[4];     // hasta 3 dígitos + null
	uint8_t i = 0;
	char tecla;

	memset(buffer,0,sizeof(buffer));

	lcd_clear();
	lcd_set_cursor(1,21);
	lcd_puts("Ingrese Valor:");

	while(!salir)
	{
		selKeypad();
		tecla = valor;
		
		char txt[10];

		itoa(alarma[opcion],txt,10);

		lcd_set_cursor(2,21);
		lcd_puts("Actual:");
		lcd_puts(txt);
		
		if(tecla >= '0' && tecla <= '9')
		{
			if(i < 3)
			{
				buffer[i] = tecla;
				i++;

				lcd_set_cursor(1,35);
				lcd_puts(buffer);
			}
		}

		else if(tecla == 'A')   // Guardar
		{
			alarma[opcion] = atoi(buffer);

			lcd_clear();
			lcd_set_cursor(1,21);
			lcd_puts("Guardado");
			_delay_ms(1000);

			salir = 1;
		}

		else if(tecla == 'B')   // Cancelar
		{
			salir = 1;
		}

		else if(tecla == 'C')   // Borrar ultimo
		{
			if(i > 0)
			{
				i--;
				buffer[i] = '\0';

				lcd_set_cursor(1,35);
				lcd_puts("    ");
				lcd_set_cursor(1,35);
				lcd_puts(buffer);
			}
		}
	}

	lcd_clear();
}

void alarmaact(){
	int totalClases      = alarma[1];
	int durClase         = alarma[2];
	int totalDescansos   = alarma[3];
	int durDescanso      = alarma[4];
	int intervalo        = alarma[5];

	int claseActual = 0;
	int descansoUsado = 0;
	
	confhora();

	while(claseActual < totalClases)
	{
		claseActual++;

		lcd_clear();
		lcd_set_cursor(1,1);
		lcd_puts("INICIA CLASE");

		char txt[20];
		sprintf(txt,"Clase %d/%d", claseActual, totalClases);
		lcd_set_cursor(2,1);
		lcd_puts(txt);
		
		lcd_set_cursor(1,21);
		lcd_puts("Hora :  Minutos");
		
		char txt1[20];
		sprintf(txt1," %d   :   %d", horas, min);
		lcd_set_cursor(2,21);
		lcd_puts(txt1);
		
		actBUZZER();
		_delay_ms(500);
		desactBUZZER();
		selKeypad();
		if(valor == '#')
		{
			lcd_clear();
			return; 
		}
		
		esperarMinutos(durClase);

		if((claseActual % intervalo == 0) &&
		(descansoUsado < totalDescansos) &&
		(claseActual < totalClases))
		{
			descansoUsado++;

			lcd_clear();
			lcd_set_cursor(1,1);
			lcd_puts("INICIA DESCANSO");

			sprintf(txt,"Descanso %d/%d", descansoUsado, totalDescansos);
			lcd_set_cursor(2,1);
			lcd_puts(txt);
			actBUZZER();
			_delay_ms(500);
			desactBUZZER();
			
			sprintf(txt1," %d   :   %d", horas, min);
			lcd_set_cursor(2,21);
			lcd_puts(txt1);
			
			selKeypad();
			if(valor == '#')
			{
				lcd_clear();
				lcd_set_cursor(1,1);
				return; 
			}
			esperarMinutos(durDescanso);
		}
	}

	lcd_clear();
	lcd_set_cursor(1,1);
	lcd_puts("JORNADA FINALIZADA");
	actBUZZER();
	_delay_ms(500);
	desactBUZZER();
	
}

void actBUZZER(){
	GPIO_WRITE_PORTC(BUZZER, HIGH);
}

void desactBUZZER(){
	GPIO_WRITE_PORTC(BUZZER, LOW);
}

void LedOn(){
	GPIO_WRITE_PORTC(Led, HIGH);
}

void LedOff(){
	GPIO_WRITE_PORTC(Led, LOW);
}

void esperarMinutos(int minutos)
{
	int i;

	for(i=0; i<minutos; i++)
	{
		//_delay_ms(60000);   // 1 minuto real
		//_delay_ms(500); // usar para pruebas
		for (int j = 0; j<=500; j++)
		{
			_delay_ms(1);
			if(valor == '#')
			{
				lcd_clear();
				lcd_set_cursor(1,1);
				return;
			}
			
		}
		min++;
		
		if (min >= 60)
		{
			lcd_set_cursor(2,21);
			lcd_puts("                        ");
			horas++;
			min = 0;
		}
		char txt1[20];
		sprintf(txt1," %d   :   %d", horas, min);
		lcd_set_cursor(2,21);
		lcd_puts(txt1);
	}
}

void confhora(){
	horas = alarma[hora_inicio]/60;
	min = alarma[hora_inicio]%60;
}