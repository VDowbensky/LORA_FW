#include "retarget.h"

static bool initialized = false;    /**< Initialize UART/LEUART */

extern uint32_t Receive_length;
volatile int txCount = 0;

void RETARGET_Init(void)
{
#if !defined(__CROSSWORKS_ARM) && defined(__GNUC__)
  setvbuf(stdout, NULL, _IONBF, 0); 
	setvbuf(stdin, NULL, _IONBF, 0);
#endif
  initialized = true;
}

#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)

PUTCHAR_PROTOTYPE
{
	RETARGET_WriteChar((uint8_t)ch);
	return ch;
}

int RETARGET_ReadChar(void)
{
	__disable_irq();
	int ret = ringbuf_pop(&cdc_rx_ring);
	__enable_irq();
	return ret;
}

int RETARGET_WriteChar(char c)
{
	__disable_irq(); 
	ringbuf_push(&cdc_tx_ring,c);
	__enable_irq(); 
	return c;
}

int stdout_putchar(int c, FILE * stream)
{
	RETARGET_WriteChar(c);
	return c; //return the character written to denote a successfull write
}

int stdin_getchar(FILE * stream)
{
	char c = RETARGET_ReadChar();
	return c;
}

int fgetc(FILE *f)
{
	int ch;
	// Чекаємо, поки в кільцевому буфері з'явиться символ з USB
	while ((ch = RETARGET_ReadChar()) == -1) tud_task(); // Прокручуємо USB стек під час очікування
	return ch;
}



