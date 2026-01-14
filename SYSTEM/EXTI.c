#include "EXTI.h"

void EXTI_Configuration(void)
{
	EXTI_InitTypeDef EXTI_InitStructure;
	
	//External interrupt pin for RF receiver 
	EXTI_InitStructure.EXTI_Channel = EXTI_CHANNEL_9;
	EXTI_InitStructure.EXTI_Debounce = EXTI_DEBOUNCE_DISABLE;
	EXTI_InitStructure.EXTI_DebounceCnt = 0;
	EXTI_InitStructure.EXTI_IntType = EXTI_NEGATIVE_EDGE;
	
	EXTI_Init(&EXTI_InitStructure);
	EXTI_IntConfig(EXTI_CHANNEL_9,ENABLE);
}
