#include "stm32f4xx.h"                  // Device header
#include "DELAY.h"
#include "sys.h"
//PG9 ---DHT11

#define DELAY_us  delay_us
#define DELAY_ms  delay_ms
static void DHT11_setmode(GPIOMode_TypeDef mode)
{
  GPIO_InitTypeDef GPIO_INSTRUCT;
	GPIO_INSTRUCT.GPIO_Mode = mode;
	GPIO_INSTRUCT.GPIO_OType = GPIO_OType_PP;
	GPIO_INSTRUCT.GPIO_Pin = GPIO_Pin_9;
	GPIO_INSTRUCT.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_INSTRUCT.GPIO_Speed  = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOG,&GPIO_INSTRUCT);
}

void DHT11_init(void)
{
 RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG,ENABLE);
 DHT11_setmode(GPIO_Mode_OUT);
// GPIO_SetBits(GPIOG,GPIO_Pin_9);
	PGout(9) = 1;
}

static int8_t DHT11_start(void)
{
  DHT11_setmode(GPIO_Mode_OUT);
	//GPIO_SetBits(GPIOG,GPIO_Pin_9);
	PGout(9) = 1;
	//GPIO_ResetBits(GPIOG,GPIO_Pin_9);
	PGout(9) = 0;
	DELAY_ms(22);
	
//	GPIO_SetBits(GPIOG,GPIO_Pin_9);
	PGout(9) = 1;
	DELAY_us(30);
	
	DHT11_setmode(GPIO_Mode_IN);
	uint16_t counter = 0;
//	while(1== GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9))
	while(1== PGin(9))
	{
	  counter++;
		DELAY_us(1);
		if(counter > 1000)//超时
		{
		 return -1;
		}
	}
	
	counter = 0;
	//while(0 == GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9))
	while(0== PGin(9))
	{
		counter++;
		DELAY_us(1);
		if(counter > 100)//超时
		{
		 return -2;
		}
	}
	
	counter = 0;
	//while(1 == GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9))
	while(1== PGin(9))
	{
		counter++;
		DELAY_us(1);
		if(counter > 100)//超时
		{
		 return -3;
		}
	}
	return 0;
}

static uint8_t DHT11_readbyte(void)
{
	uint8_t data = 0;//0000 0000
	for(int i = 0;i< 8;i++)
	{
    //while(0 ==GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9));//低电平时间耗完
		while(0== PGin(9));
		DELAY_us(50);//50ms还是高就能判断数字是0还是1
		//if(1 ==GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9))
		if(1== PGin(9))
		{
		 data |= (1<<(7-i));
		}
	//	while(1 ==GPIO_ReadInputDataBit(GPIOG,GPIO_Pin_9));
		while(1== PGin(9));
	}
	return data;
}

int8_t  DHT11_gettemphum(uint8_t* buff)   //5个
{
  int8_t result = 	DHT11_start();
	if(result < 0)
	{
	 return result;
	}
	
  for(int i =0;i<5;i++)
	{
	 buff[i] =  DHT11_readbyte();
	}
	
	uint8_t cheaksum = 0;
	cheaksum = buff[0] + buff[1] + buff[2] + buff[3] ;
	if(cheaksum != buff[4])
	{
	 return -4;
	}
	return 0;
}
