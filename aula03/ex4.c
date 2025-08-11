// Exemplo básico de USART (interface serial via USB)

#include <stm32f4xx_conf.h>
#include <hal.h>
#include <usart.h>
#include <libc.h>

int main(void)
{
	char buf[100];

	uart_init(USART_PORT, 115200, 0);

	while (1)
	{
		printf("hello world!\n");
		delay_ms(1000);
		if (kbhit())
		{
			gets(buf);
			printf("> %s\n", buf);
		}
	}

	return 0;
}