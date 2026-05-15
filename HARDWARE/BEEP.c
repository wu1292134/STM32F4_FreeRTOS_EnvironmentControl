#include "stm32f4xx.h"                  // Device header
//BEEP--20--PF8
void BEEP_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF,ENABLE);

	GPIO_InitTypeDef GPIO_INSTRUCT;
	GPIO_INSTRUCT.GPIO_Mode = GPIO_Mode_OUT;//输出模式
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;//推挽模式
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_8;//引脚选择
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_UP;//上拉输入
	GPIO_INSTRUCT.GPIO_Speed = GPIO_Speed_100MHz;//输出速率
	GPIO_Init(GPIOF,&GPIO_INSTRUCT);
}

void BEEP_on(void)
{
 GPIO_SetBits(GPIOF,GPIO_Pin_8);
}

void BEEP_off(void)
{
 GPIO_ResetBits(GPIOF,GPIO_Pin_8);
}
