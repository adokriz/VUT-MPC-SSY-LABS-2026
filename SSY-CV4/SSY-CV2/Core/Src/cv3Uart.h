/*
 * cv3Uart.h
 *
 *  Created on: 3. 3. 2026
 *      Author: Student
 */

#ifndef SRC_CV3UART_H_
#define SRC_CV3UART_H_

void printString();
void uartReceive();
void printReceiveComplete();


static void CLI_UART_Send(const uint8_t *data, uint16_t len);
void CLI_UART_Print(const char *s);
void CLI_UART_Printf(const char *fmt, ...);
void CLI_UART_OnRxByte(uint8_t b);
int CLI_RX_GetChar(void);
void CLI_UART_Init();
void CLI_UART_RxCpltHook(UART_HandleTypeDef *huart);
void CLI_UART_Process(void);
void CLI_HandleLine(char *line);
void CLI_ShowHelp(void);



#endif /* SRC_CV3UART_H_ */
