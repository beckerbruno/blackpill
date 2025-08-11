#include <stm32f4xx_conf.h>
#include <hal.h>
#include <usart.h>

int main(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	/* GPIOC Peripheral clock enable. */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

	/* configure board LED as output */
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOC, &GPIO_InitStructure);	

	while (1) {
		delay_ms(500);

		GPIO_SetBits(GPIOC, GPIO_Pin_13);

		delay_ms(500);

		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
	}
	
	return 0;
}
