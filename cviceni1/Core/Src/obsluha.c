/*
 * obsluha.c
 *
 *  Created on: 10. 2. 2026
 *      Author: Student
 */

#include "obsluha.h"
#include "usart.h"

extern UART_HandleTypeDef huart3;

PUTCHAR_PROTOTYPE
{
    HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}

