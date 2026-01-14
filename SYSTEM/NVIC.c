/* Includes ------------------------------------------------------------------------------------------------*/
#include "NVIC.h"


/*********************************************************************************************************//**
  * @brief  Configure the NVIC vector table.
  * @retval None
  ***********************************************************************************************************/
void NVIC_Configuration(void)
{
  NVIC_SetVectorTable(NVIC_VECTTABLE_FLASH, 0x0);     /* Set the Vector Table base location at 0x00000000   */

	/*Priotity Setting*/
#ifdef EVB_65232
	NVIC_SetPriority(MCTM0_UP_IRQn ,1);
	NVIC_SetPriority(GPTM0_G_IRQn,2);
	NVIC_SetPriority(BFTM0_IRQn,3);
	NVIC_SetPriority(BFTM1_IRQn,3);
	NVIC_SetPriority(CMP0_IRQn,0);
#elif defined(EVB_65240)
	NVIC_SetPriority(ADC1_IRQn,0);
	NVIC_SetPriority(BFTM0_IRQn,2);
	NVIC_SetPriority(GPTM0_G_IRQn,1);
	
#if (CFAN_EVB_65240 == 1)	
	NVIC_SetPriority(EXTI4_9_IRQn,3);
#endif
#else
#endif
	
	/*Enable the Interrupts*/
#ifdef EVB_65232
	NVIC_EnableIRQ(MCTM0_UP_IRQn);
#if (IPD_TIME_BASE==1)
	NVIC_EnableIRQ(BFTM1_IRQn);
	NVIC_EnableIRQ(CMP0_IRQn);
#endif
#elif defined(EVB_65240)
	NVIC_EnableIRQ(ADC1_IRQn);
#if (CFAN_EVB_65240 == 1)	
	NVIC_EnableIRQ(EXTI4_9_IRQn);//For RF INT
#endif
#else
#endif		                                                                
  NVIC_EnableIRQ(BFTM0_IRQn);	
	NVIC_EnableIRQ(GPTM0_G_IRQn);
  
	
}
