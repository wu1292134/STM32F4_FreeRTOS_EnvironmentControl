#include "stm32f4xx.h"                  // Device header

uint8_t KEY_flag = 0;
void EXTI_init(void)
{
	//1 使能GPIOA和GPIOE组的时钟
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);
	//2 设置脚位功能--上拉输入
	GPIO_InitTypeDef GPIO_INSTRUCT;
	GPIO_INSTRUCT.GPIO_Mode = GPIO_Mode_IN;
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_0;
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_INSTRUCT.GPIO_Speed = GPIO_Speed_100MHz;	
	GPIO_Init(GPIOA,&GPIO_INSTRUCT);

	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4;
	//3 使配置生效
	GPIO_Init(GPIOE,&GPIO_INSTRUCT);
	//4 使能SYSCFG的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG,ENABLE);
	//5 EXTI与GPIO连接
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA, EXTI_PinSource0);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource2);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource3);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource4);
	//6  EXTI结构体进行配置
	EXTI_InitTypeDef EXTI_INSTRUCT;
	EXTI_INSTRUCT.EXTI_Line = EXTI_Line0 | EXTI_Line2 |  EXTI_Line3 | EXTI_Line4;//外部中断线0
	EXTI_INSTRUCT.EXTI_LineCmd = ENABLE;//开启
	EXTI_INSTRUCT.EXTI_Mode = EXTI_Mode_Interrupt;//中断模式
	EXTI_INSTRUCT.EXTI_Trigger = EXTI_Trigger_Falling;//下降沿触发
	//7 使EXTI的配置生效 
	EXTI_Init(&EXTI_INSTRUCT);
	//8 NVIC结构体配置
	NVIC_InitTypeDef NVIC_INSTRUCT;
	NVIC_INSTRUCT.NVIC_IRQChannel = EXTI0_IRQn ;//中断通道0
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;//使能
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级 0-3
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 0;//响应优先级 0-3
	NVIC_Init(&NVIC_INSTRUCT);
	
	NVIC_INSTRUCT.NVIC_IRQChannel = EXTI2_IRQn ;//中断通道2
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;//使能
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级 0-3
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 0;//响应优先级 0-3
	NVIC_Init(&NVIC_INSTRUCT);
	
	NVIC_INSTRUCT.NVIC_IRQChannel = EXTI3_IRQn ;//中断通道2
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;//使能
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 2;//抢占优先级 0-3
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 0;//响应优先级 0-3
	NVIC_Init(&NVIC_INSTRUCT);
	
	NVIC_INSTRUCT.NVIC_IRQChannel = EXTI4_IRQn ;//中断通道2
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;//使能
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 3;//抢占优先级 0-3
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 0;//响应优先级 0-3
	//9 使NVIC的配置生效  
	NVIC_Init(&NVIC_INSTRUCT);
}


void EXTI0_IRQHandler(void)
{
 //10获取中断标志位
	if(EXTI_GetITStatus(EXTI_Line0) == SET)
	{
	 //11 具体业务代码
		if(0 == GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0))
		{
				KEY_flag = 1;
		}
	 //12 清除中断标志位 	
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

void EXTI2_IRQHandler(void)
{
 //10获取中断标志位
	if(EXTI_GetITStatus(EXTI_Line2) == SET)
	{
	 //11 具体业务代码
		if(0 == GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_2))
		{
				KEY_flag = 2;
		}
	 //12 清除中断标志位 	
		EXTI_ClearITPendingBit(EXTI_Line2);
	}
}

void EXTI3_IRQHandler(void)
{
 //10获取中断标志位
	if(EXTI_GetITStatus(EXTI_Line3) == SET)
	{
	 //11 具体业务代码
		if(0 == GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_3))
		{
				KEY_flag = 3;
		}

	 //12 清除中断标志位 	
		EXTI_ClearITPendingBit(EXTI_Line3);
	}
}

void EXTI4_IRQHandler(void)
{
 //10获取中断标志位
	if(EXTI_GetITStatus(EXTI_Line4) == SET)
	{
	 //11 具体业务代码
		if(0 == GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_4))
		{
				KEY_flag = 4;
		}
	 //12 清除中断标志位 	
		EXTI_ClearITPendingBit(EXTI_Line4);
	}
}


