#include "stm32f4xx.h"                  // Device header
//LED0-21-PF9
//LED1-22-PF10
//FSMC_D10-66-PE13
//FSMC_D11-67-PE14
void LED_init(void)
{
//对应时钟使能（GPIO供电）
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);
//设置功能脚位--推挽输出
	GPIO_InitTypeDef GPIO_INSTRUCT;
	GPIO_INSTRUCT.GPIO_Mode = GPIO_Mode_OUT;//输出模式
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;//推挽模式
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;//引脚选择
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_UP;//上拉输入
	GPIO_INSTRUCT.GPIO_Speed = GPIO_Speed_100MHz;//输出速率
//使配置生效
	GPIO_Init(GPIOF,&GPIO_INSTRUCT);
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;//引脚选择
	GPIO_Init(GPIOE,&GPIO_INSTRUCT);
	
	GPIO_SetBits(GPIOF,GPIO_Pin_9 | GPIO_Pin_10);
	GPIO_SetBits(GPIOE,GPIO_Pin_13 | GPIO_Pin_14);
}

void LED1_on(void)
{GPIO_ResetBits(GPIOF,GPIO_Pin_9);}
void LED2_on(void)
{GPIO_ResetBits(GPIOF,GPIO_Pin_10);}
void LED3_on(void)
{GPIO_ResetBits(GPIOE,GPIO_Pin_13);}
void LED4_on(void)
{GPIO_ResetBits(GPIOE,GPIO_Pin_14);}

void LED1_off(void)
{GPIO_SetBits(GPIOF,GPIO_Pin_9);}
void LED2_off(void)
{GPIO_SetBits(GPIOF,GPIO_Pin_10);}
void LED3_off(void)
{GPIO_SetBits(GPIOE,GPIO_Pin_13);}
void LED4_off(void)
{GPIO_SetBits(GPIOE,GPIO_Pin_14);}





