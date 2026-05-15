#ifndef __USART__H_
#define __USART__H_
void USART1_init(void);
void USART1_sendata(uint8_t data);
void USART1_sendarray(uint8_t *array,uint16_t length);
void USART1_sendstring(char *string);
extern uint8_t USART1_flag;
void USART2_init(void);
extern uint8_t USART2_flag;
#endif
