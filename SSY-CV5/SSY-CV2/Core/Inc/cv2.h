/*
 * cv2.h
 *
 *  Created on: 24. 2. 2026
 *      Author: Student
 */

#ifndef INC_CV2_H_
#define INC_CV2_H_

void LED_init();
void LED_ON(int gpioPin);
void LED_OFF(int gpioPin);
void toggleLed(int gpioPin);
void blinkThreeTimes(int gpioPin);
unsigned int buttonDebounce();
void turnBlueLedWithButton();
void BUTTON_init();
void halLedOn();

#endif /* INC_CV2_H_ */
