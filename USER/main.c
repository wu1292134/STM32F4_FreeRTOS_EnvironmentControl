#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "delay.h"
#include "LED.h"
#include "BEEP.h"
#include "USART.h"
#include <stdio.h>
#include "KEY.h"
#include "EXTI.h"
#include "OLED.h"
#include "ONEWIREBUS.h"
#include "queue.h"
#include "semphr.h"

TaskHandle_t LED_handler;
void LED_task(void *);

TaskHandle_t BEEP_handler;
void BEEP_task(void *);

TaskHandle_t KEY_handler;
void KEY_task(void *);

TaskHandle_t DHT11_handler;
void DHT11_task(void *);

TaskHandle_t OLED_handler;
void OLED_task(void *);

TaskHandle_t START_handler;
void START_task(void *);

QueueHandle_t QUEUE_handler = NULL; // 必须初始化为NULL

QueueHandle_t BINARY_xsemaphore;
typedef struct
{
    uint8_t temp;
    uint8_t hum;
} dht11;

int main(void)
{
    delay_init(168);
    USART1_init();
    
    QUEUE_handler = xQueueCreate(10, sizeof(dht11));
	  BINARY_xsemaphore = xSemaphoreCreateBinary();//二值信号量
   xSemaphoreGive(BINARY_xsemaphore);//释放二值信号量
    xTaskCreate((TaskFunction_t)START_task,
                (const char *)"START_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)12,
                (TaskHandle_t)&START_handler
               );

    vTaskStartScheduler();
}

void START_task(void *arg)
{
    xTaskCreate((TaskFunction_t)LED_task,
                (const char *)"LED_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)8,
                (TaskHandle_t)&LED_handler
               );
                             
    xTaskCreate((TaskFunction_t)BEEP_task,
                (const char *)"BEEP_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)8,
                (TaskHandle_t)&BEEP_handler
               );
                             
    xTaskCreate((TaskFunction_t)KEY_task,
                (const char *)"KEY_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)10,
                (TaskHandle_t)&KEY_handler
               );    
                             
    xTaskCreate((TaskFunction_t)DHT11_task,
                (const char *)"DHT11_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)11,
                (TaskHandle_t)&DHT11_handler
               );    
                             
    xTaskCreate((TaskFunction_t)OLED_task,
                (const char *)"OLED_task",
                (uint16_t)130,
                (void *)NULL,
                (UBaseType_t)10,
                (TaskHandle_t)&OLED_handler
               );    
                             
    vTaskDelete(START_handler);
}

void LED_task(void *arg)
{
    LED_init();
    while(1)
    {
			  xSemaphoreTake(BINARY_xsemaphore,portMAX_DELAY);//获取二值信号量
        GPIO_ToggleBits(GPIOF, GPIO_Pin_9);
        printf("LED task running\r\n");
			  xSemaphoreGive(BINARY_xsemaphore);//释放二值信号量
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}

void BEEP_task(void *arg)
{
    BEEP_init();
    while(1)
    {
		 xSemaphoreTake(BINARY_xsemaphore,portMAX_DELAY);//获取二值信号量
			GPIO_ToggleBits(GPIOF, GPIO_Pin_8);
			printf("BEEP task running\r\n");
			xSemaphoreGive(BINARY_xsemaphore);//释放二值信号量
			vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}

void KEY_task(void *arg)
{
    EXTI_init();
    while(1)
    {
        if(KEY_flag == 1)
        {
            vTaskSuspend(LED_handler);
            KEY_flag = 0;
        }
        if(KEY_flag == 2)
        {
            vTaskResume(LED_handler);
            KEY_flag = 0;
        }
        if(KEY_flag == 3)
        {
						vQueueDelete(QUEUE_handler);
					  QUEUE_handler = NULL; 
            KEY_flag = 0;
        }
        vTaskDelay(100/portTICK_PERIOD_MS); // 缩短按键检测周期
    }
}

void DHT11_task(void *arg)
{
    DHT11_init();
    uint8_t buff[5] = {0};
    dht11 resultsend;
    BaseType_t xStatus;
    
    while(1)
    {
        DHT11_gettemphum(buff);
        resultsend.hum = buff[0];
        resultsend.temp = buff[2];
        if(QUEUE_handler != NULL)
        {
            xQueueSend(QUEUE_handler, &resultsend, pdMS_TO_TICKS(1000));
        }
        
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}

void OLED_task(void *arg)
{
    OLED_Init();
    OLED_Clear();
    dht11 resultreceive;
    BaseType_t xStatus;
    
    while(1)
    {
        if(QUEUE_handler != NULL)
        {
            xQueueReceive(QUEUE_handler, &resultreceive, pdMS_TO_TICKS(1000));
						OLED_ShowNum(1, 1, resultreceive.hum, 2, 16);
						OLED_ShowNum(20, 1, resultreceive.temp, 2, 16);
        }
				vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}