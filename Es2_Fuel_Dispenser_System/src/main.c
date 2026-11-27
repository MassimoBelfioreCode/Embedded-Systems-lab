/*
 * main.c
 *
 *  Created on: 17 ott 2023
 *      Author: massimo
 */

#include "stm32_unict_lib.h"
#include <stdio.h>

/*
 * Ve = 0.5  l(litri)/s     velocità erogazione
 * deltaT = 5ms = 5 * 10^-3 s = 0.005
 * delta carb = 5*10^-2 / 5 * 10*(-3) = 5 * 10^(-2) litri = 0.05
 *
 * costo = 1.5 €/l  delta€ = 1.5 * 5 * 10^-2 = 0.0075
 *
 * SEL è il nostro stato di IDLE
 * */

enum {
	SEL, EROG, STOP
};

enum {
	AMNT, CNTEUR
};

volatile int amount = 0;
volatile int state = SEL;

int time = 0;
float price_count = 0.0;


void print(int, int, char *);

void setup(){

	DISPLAY_init();
	GPIO_init(GPIOB);
	GPIO_init(GPIOC);

	GPIO_config_output(GPIOB, 0);
	GPIO_config_output(GPIOC, 2);
	GPIO_config_input(GPIOB, 10);
	GPIO_config_input(GPIOB, 4);
	GPIO_config_input(GPIOB, 5);
	GPIO_config_input(GPIOB, 6);
	GPIO_config_output(GPIOB, 8); //accende i 2 punti decimali del display

	//tasto X
	GPIO_config_EXTI(GPIOB, EXTI10);
	EXTI_enable(EXTI10, FALLING_EDGE);

	//tasto Y
	GPIO_config_EXTI(GPIOB, EXTI4);
	EXTI_enable(EXTI4, FALLING_EDGE);

	//tasto Z
	GPIO_config_EXTI(GPIOB, EXTI5);
	EXTI_enable(EXTI5, FALLING_EDGE);

	//tasto T
	GPIO_config_EXTI(GPIOB, EXTI6);
	EXTI_enable(EXTI6, FALLING_EDGE);
}


void print(int val, int visualize, char *str){
	switch (visualize){

		case AMNT:{
			sprintf(str, "%4d", val);
			DISPLAY_puts(0, str);
			break;
		}
		case CNTEUR:{
			sprintf(str, "%4d", val);
			DISPLAY_puts(0, str);
			break;
		}
		default:{
			DISPLAY_putc(0, 0);
			break;
		}
	}
}


int main(){

	setup();
	char s[5];

	for(;;){
		switch(state){

		case SEL:{

			print(amount, AMNT, s);
			break;
		}

		case EROG:{

			delay_ms(10);
			time++;

			if(time == 50){ //quando time = 50 significa che sono passati 500ms
				GPIO_toggle(GPIOC, 2);
				time = 0; //il tempo si riazzera
			}

			price_count += 0.0075;
			print(price_count*100, CNTEUR, s);

			if(price_count >= amount){
				state = STOP;
				GPIO_write(GPIOB, 8, 1);
				GPIO_write(GPIOB, 0, 1);
				GPIO_write(GPIOC, 2, 0);
			}
			break;
		}

		}
	}

	return 0;
}


void EXTI4_IRQHandler(void){
	if(EXTI_isset(EXTI4)){
		if(state == SEL)
			amount += 5;
	}
	EXTI_clear(EXTI4);
}


void EXTI9_5_IRQHandler(void){
	if(EXTI_isset(EXTI5)){
		if(state == SEL){
			amount = 0;
		}
		EXTI_clear(EXTI5);
	}
	if(EXTI_isset(EXTI6)){
		if(state == SEL){
			state = EROG;
		}

		if(state == STOP){
			state = SEL;
			GPIO_write(GPIOB, 0, 0); //spengo il led rosso
			GPIO_write(GPIOB, 8, 0);
			price_count = 0;
			amount = 0;
		}
		EXTI_clear(EXTI6);
	}
}


void EXTI15_10_IRQHandler(void){
	if(EXTI_isset(EXTI10)){
		if(state == SEL)
			amount += 20;
		EXTI_clear(EXTI10);
	}
}
