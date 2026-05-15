#include "stm32f4xx.h"                  // Device header
#include <stdio.h>

uint8_t USART1_flag = 0;
uint8_t USART2_flag = 0;
//PA9--USART1_TX
//PA10--USART1_RX
void USART1_init(void)
{
//1 使能对应GPIOA组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
//2 设置功能脚位(TX复用推挽)(RX上拉输入)
  GPIO_InitTypeDef GPIO_INSTRUCT;	
	GPIO_INSTRUCT.GPIO_Mode = GPIO_Mode_AF;//复用
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_INSTRUCT.GPIO_Speed = GPIO_Speed_100MHz;
//3 使配置生效
	GPIO_Init(GPIOA,&GPIO_INSTRUCT);
//4 使能USART1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
//5 将GPIO复用为串口PA9--U1_TX  PA10--U1_RX
  GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);
//6 USART1结构体配置  USART_InitTypeDef	
	USART_InitTypeDef USART_INSTRUCT;
	USART_INSTRUCT.USART_BaudRate = 9600;//波特率
	USART_INSTRUCT.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//硬件流控
	USART_INSTRUCT.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_INSTRUCT.USART_Parity = USART_Parity_No;//校验位
	USART_INSTRUCT.USART_StopBits = USART_StopBits_1;//停止位
	USART_INSTRUCT.USART_WordLength = USART_WordLength_8b;//字长
//7 使USART1配置生效
 USART_Init(USART1,&USART_INSTRUCT);
//8 启动USART1接收中断
USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
//9 配置NVIC结构体
  NVIC_InitTypeDef NVIC_INSTRUCT;
	NVIC_INSTRUCT.NVIC_IRQChannel = USART1_IRQn;
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 1;
//10 使NVIC配置生效
  NVIC_Init(&NVIC_INSTRUCT);
//11 启用USART1
  USART_Cmd(USART1,ENABLE);
}

//12USART中断函数
void USART1_IRQHandler(void)
{
//1）获取中断标志位
  if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)//PC-->MCU	
	{
		//2）具体业务代码处理
	  uint8_t DATA =  USART_ReceiveData(USART1);
		if(0X11 == DATA)
		{
		  USART1_flag = 1;
			USART_SendData(USART1,0XCC);//MCU-->PC
		}
		if(0X22 == DATA)
		{
		  USART1_flag = 2;
			USART_SendData(USART1,0XDD);//MCU-->PC
		}
		//3）清空中断标志位
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
}

void USART1_sendata(uint8_t data) 
{
  USART_SendData(USART1,data);
 	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
}

void USART1_sendarray(uint8_t *array,uint16_t length)
{
	 for(int i = 0;i <length;i++)
	{
		USART1_sendata(array[i]);
	}
}

void USART1_sendstring(char *string)
{
	 for(int i = 0;string[i] !='\0';i++)
	{
		 USART1_sendata(string[i]);
	}
}

int fputc(int ch,FILE*f)
{
  USART1_sendata(ch);
	return ch;
}

//PA2--USART2_TX
//PA3--USART2_RX
void USART2_init(void)
{
//1 使能对应GPIOA组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
//2 设置功能脚位(TX复用推挽)(RX上拉输入)
  GPIO_InitTypeDef GPIO_INSTRUCT;	
	GPIO_INSTRUCT.GPIO_Mode = GPIO_Mode_AF;//复用
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_INSTRUCT.GPIO_Speed = GPIO_Speed_100MHz;
//3 使配置生效
	GPIO_Init(GPIOA,&GPIO_INSTRUCT);
//4 使能USART1的时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
//5 将GPIO复用为串口PA2--U2_TX  PA3--U2_RX
  GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_USART2);	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource3,GPIO_AF_USART2);
//6 USART2结构体配置  USART_InitTypeDef	
	USART_InitTypeDef USART_INSTRUCT;
	USART_INSTRUCT.USART_BaudRate = 9600;//波特率
	USART_INSTRUCT.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//硬件流控
	USART_INSTRUCT.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_INSTRUCT.USART_Parity = USART_Parity_No;//校验位
	USART_INSTRUCT.USART_StopBits = USART_StopBits_1;//停止位
	USART_INSTRUCT.USART_WordLength = USART_WordLength_8b;//字长
//7 使USART2配置生效
 USART_Init(USART2,&USART_INSTRUCT);
//8 启动USART2接收中断
USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);
//9 配置NVIC结构体
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//优先级分组2
  NVIC_InitTypeDef NVIC_INSTRUCT;
	NVIC_INSTRUCT.NVIC_IRQChannel = USART2_IRQn;
	NVIC_INSTRUCT.NVIC_IRQChannelCmd = ENABLE;
	NVIC_INSTRUCT.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_INSTRUCT.NVIC_IRQChannelSubPriority = 2;
//10 使NVIC配置生效
  NVIC_Init(&NVIC_INSTRUCT);
//11 启用USART2
  USART_Cmd(USART2,ENABLE);
}

//12USART中断函数
void USART2_IRQHandler(void)
{
//1）获取中断标志位
  if(USART_GetITStatus(USART2,USART_IT_RXNE) == SET)//PC-->MCU	
	{
		//2）具体业务代码处理
	  uint8_t DATA =  USART_ReceiveData(USART2);
		if(0X11 == DATA)
		{
		  USART2_flag = 1;
			USART_SendData(USART2,0XCC);//MCU-->PC "LED_on"
		}
		if(0X22 == DATA)
		{
		  USART2_flag = 2;
			USART_SendData(USART2,0XDD);//MCU-->PC
		}
		//3）清空中断标志位
		USART_ClearITPendingBit(USART2,USART_IT_RXNE);
	}
}

