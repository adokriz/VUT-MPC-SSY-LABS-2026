/*
 * cv2.c
 *
 *  Created on: 24. 2. 2026
 *      Author: Student
 */
#include "main.h"
#include "stm32f4xx_hal.h"


void LED_init(){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	//RED LED
	GPIOB->MODER &= ~(3U<<(14*2));
	GPIOB->MODER |= (1U<<(14*2));
	//GREEN LED
	GPIOB->MODER &= ~(3U<<(0*2));
	GPIOB->MODER |= (1U<<(0*2));
	//BLUE LED
	GPIOB->MODER &= ~(3U<<(7*2));
	GPIOB->MODER |= (1U<<(7*2));
}

void LED_ON(int gpioPin){
	GPIOB->BSRR = ( 1 << gpioPin );
	//HAL_Delay (1000);
}

void LED_OFF(int gpioPin){
	GPIOB->BSRR = ( 1 << (gpioPin + 16));
	//HAL_Delay (1000);
}

void blinkThreeTimes(int gpioPin) {
	for(int i=0; i<3; i++){
		LED_ON(gpioPin);
		LED_OFF(gpioPin);
	}
}

void toggleLed(int gpioPin){
	GPIOB->ODR ^= (1 << gpioPin);
}



void BUTTON_init(){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

	GPIOC->MODER &= ~(3U<<(13*2));

	//GPIOC->PUPDR &= ~(3U<<(13*2));
	//GPIOC->PUPDR |= (1<< 13*2);
}

unsigned int buttonDebounce(){
	unsigned int state1 = GPIOC->IDR & (1 << 13);
	HAL_Delay (30);
	unsigned int state2 = GPIOC->IDR & (1 << 13);

	if ((state1) == (state2)){
		return state2;
	}

	return 0;
}

void turnBlueLedWithButton() {
	unsigned int buttonState = buttonDebounce();

	if (buttonState){
		LED_ON(7);
		LED_OFF(7);
	}
}


void halLedOn(){
	//HAL_GPIO_TogglePin();
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
}

