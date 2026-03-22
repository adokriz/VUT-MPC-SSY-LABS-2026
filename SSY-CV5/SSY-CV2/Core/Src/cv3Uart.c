/*
 * cv3Uart.c
 *
 *  Created on: 3. 3. 2026
 *      Author: Student
 */
#include "usart.h"
#include <string.h>
#include "cv2.h"
#include <stdio.h>
#include <stdarg.h>
#include "adc.h"
#include "tim.h"

//static char cli_line_buf[128];
static uint8_t rx_byte;

#define CLI_RX_BUF_SIZE 256
#define CLI_LINE_BUF_SIZE 128

static volatile uint8_t  cli_rx_buf[CLI_RX_BUF_SIZE];
static volatile uint16_t cli_rx_head = 0;
static volatile uint16_t cli_rx_tail = 0;

extern volatile uint8_t adc_periodic;
extern volatile uint32_t adc_interval_seconds;


static char cli_line_buf[CLI_LINE_BUF_SIZE];
static uint16_t cli_line_len = 0;

static uint8_t echo = 0;
static uint8_t cli_uart_rx1 = 0;

void printString(){
	uint8_t string[20] = "Hello from STM32!\r\n";
	uint16_t stringLength = strlen(string);

	HAL_UART_Transmit(&huart3, string, stringLength, 100);
}

void printReceiveComplete() {
	uint8_t string[20] = "ReceiveCompleted!\r\n";
	uint16_t stringLength = strlen(string);

	HAL_UART_Transmit(&huart3, string, stringLength, 100);
	HAL_UART_Transmit(&huart3, &rx_byte, 1, 100);

	uartReceive();
}


void uartReceive(){
	HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
}


static void CLI_UART_Send(const uint8_t *data, uint16_t len)
{
    if (data == NULL || len == 0) {
        return;
    }

    while (HAL_UART_Transmit(&huart3, (uint8_t*)data, len, 1000) == HAL_BUSY) {
        HAL_Delay(1);
    }
}

void CLI_UART_Print(const char *s)
{
    if (s == NULL) return;
    CLI_UART_Send((const uint8_t*)s, (uint16_t)strlen(s));
}

void CLI_UART_Printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    CLI_UART_Print(buf);
}

void CLI_UART_OnRxByte(uint8_t b)
{
    uint16_t next = (cli_rx_head + 1u) % CLI_RX_BUF_SIZE;

    if (next != cli_rx_tail) {
        cli_rx_buf[cli_rx_head] = b;
        cli_rx_head = next;
    } else {

    }
}


int CLI_RX_GetChar(void)
{
    if (cli_rx_head == cli_rx_tail) {
        return -1;
    }

    uint8_t c = cli_rx_buf[cli_rx_tail];
    cli_rx_tail = (cli_rx_tail + 1u) % CLI_RX_BUF_SIZE;
    return (int)c;
}

void CLI_UART_Init()
{

    cli_rx_head = 0;
    cli_rx_tail = 0;
    cli_line_len = 0;
    echo = 1;

    CLI_UART_Print("\r\nCLI ready (UART3). Type 'help' for commands.\r\n> ");

    (void)HAL_UART_Receive_IT(&huart3, &cli_uart_rx1, 1);
}

void CLI_UART_RxCpltHook(UART_HandleTypeDef *huart)
{
	if (huart == NULL) return;

	if (huart->Instance == USART3) {
		CLI_UART_OnRxByte(cli_uart_rx1);
	    (void)HAL_UART_Receive_IT(&huart3, &cli_uart_rx1, 1);
	}
}

void CLI_UART_Process(void)
{
    int ch;

    while ((ch = CLI_RX_GetChar()) >= 0) {
        char c = (char)ch;

        /* Enter (CR nebo LF) */
        if (c == '\r' || c == '\n') {

            if (echo) {
                CLI_UART_Print("\r\n");
            }

            if (cli_line_len > 0) {
                cli_line_buf[cli_line_len] = '\0';
                CLI_HandleLine(cli_line_buf);
                cli_line_len = 0;
                CLI_UART_Print("> ");
            } else {
                /* prázdný řádek – jen prompt */
                CLI_UART_Print("> ");
            }

            continue;
        }

        /* Backspace nebo DEL */
        if (c == '\b' || c == 0x7F) {
            if (cli_line_len > 0) {
                cli_line_len--;

                if (echo) {
                    /* Většina terminálů: smazání znaku = "\b \b" */
                    CLI_UART_Print("\b \b");
                }
            } else {
                /* nic k mazání – volitelně lze poslat bell '\a' */
            }
            continue;
        }

        /* Běžný znak – přidat do line bufferu */
        if (cli_line_len < (CLI_LINE_BUF_SIZE - 1u)) {
            cli_line_buf[cli_line_len++] = c;

            if (echo) {
                CLI_UART_Send((uint8_t*)&c, 1);
            }
        } else {
            /* Overflow řádku – zahodit a začít znovu */
            cli_line_len = 0;
            CLI_UART_Print("\r\nLine too long, clearing.\r\n> ");
        }
    }
}


void CLI_ShowHelp(void)
{
    CLI_UART_Print(
        "Available commands:\r\n"
        "  help, ?                      - show this help\r\n"
        "  RLED ON                      - turns red led on\r\n"
    	"  RLED OFF                     - turns red led off\r\n"
        "  ECHO                       	- enable/disable console echo\r\n"
        "  STATE                      	- button state\r\n"
    	"  adc                      	- start adc conversion\r\n"
    );
}

void CLI_HandleLine(char *line)
{
    /* Trim: odstranění mezer na začátku a na konci */
    char *p = line;
    while (*p == ' ' || *p == '\t') p++;

    char *end = p + strlen(p);
    while (end > p && (end[-1] == ' ' || end[-1] == '\t')) {
        *--end = '\0';
    }

    if (*p == '\0') {
        return; /* prázdný příkaz */
    }

    /* první token = příkaz */
    char *cmd = strtok(p, " ");
    if (cmd == NULL) return;

    /* help */
    if (strcmp(cmd, "help") == 0 || strcmp(cmd, "?") == 0) {
        CLI_ShowHelp();
        return;
    }

    /* RLED */
       if (strcmp(cmd, "RLED") == 0) {
           char *arg = strtok(NULL, " ");
           if (!arg) {
               CLI_UART_Print("Usage: RLED <ON/OFF>\r\n");
               return;
           }

           if (strcmp(arg, "ON") == 0){
        	   LED_ON(14);
        	   return;
           } else if (strcmp(arg, "OFF") == 0){
        	   LED_OFF(14);
        	   return;
           } else {
        	   CLI_UART_Print("Usage: RLED <ON/OFF>\r\n");
        	   return;
           }
       }

       if (strcmp(cmd, "RLED?") == 0) {
    	   CLI_UART_Print("Usage: RLED <ON/OFF>\r\n");
       }

       if (strcmp(cmd, "ECHO") == 0) {
           echo = !echo;
           CLI_UART_Print(echo ? "Echo ON\r\n" : "Echo OFF\r\n");
           return;
       }

       if(strcmp(cmd, "STATE") == 0) {
    	   if (buttonDebounce()) {
    	           CLI_UART_Print("Button is PRESSED\r\n");
    	       } else {
    	           CLI_UART_Print("Button is RELEASED\r\n");
    	       }
       }

/*       if (strcmp(cmd, "adc") == 0) {
           HAL_ADC_Start_IT(&hadc1);  // spustenie prevodu
           adc_periodic = !adc_periodic;

           if (adc_periodic) {
                   CLI_UART_Print("Periodic ADC started.\r\n");
                   HAL_TIM_Base_Start_IT(&htim6);
               } else {
                   CLI_UART_Print("Periodic ADC stopped.\r\n");
                   HAL_TIM_Base_Stop_IT(&htim6);
               }
           //CLI_UART_Print("Measuring...\r\n");


           return;
       }
*/

       if (strcmp(cmd, "adc") == 0) {

           char *arg = strtok(NULL, " ");

           // Bez argumentu → toggle ON/OFF
           if (!arg) {
               adc_periodic = !adc_periodic;

               if (adc_periodic) {
                   CLI_UART_Print("Periodic ADC started.\r\n");
                   HAL_TIM_Base_Start_IT(&htim6);
               } else {
                   CLI_UART_Print("Periodic ADC stopped.\r\n");
                   HAL_TIM_Base_Stop_IT(&htim6);
               }
               return;
           }

           // S argumentom → nastav interval
           int val = atoi(arg);

           if (val == 1 || val == 5 || val == 10) {
               adc_interval_seconds = val;
               CLI_UART_Printf("ADC interval set to %d seconds.\r\n", val);
           } else {
               CLI_UART_Print("Usage: adc [1|5|10]\r\n");
           }

           return;
       }



       CLI_UART_Print("Unknown command. Type 'help'.\r\n");
}


