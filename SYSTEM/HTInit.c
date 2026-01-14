#include "HTInit.h"
#include "ProtectUnit.h"

void HT32_Init(void)
{
	NVIC_Configuration(); /* NVIC configuration                                                 */
	CKCU_Configuration(); /* System Related configuration                                       */
	FOC_EVB_GPIO_Configuration();/* GPIO Related configuration                                  */
	UART_Configuration(); /* UART Related configuration                                        	*/
	USART_Configuration();/* USART Related configuration                                        */
	ADC_Configuration();  /* ADC configuration 		                                     					*/
	MCTM_Configuration(); /* PWM configuration 																									*/
	GPTM_Configuration(); /* GPTM configuration 																								*/ 											
	OPA_Configuration();  /* OPA configuration 																									*/
	SCTM_Configuration(); /* SCTM configuration																									*/
	BFTM_Configuration(); /* BFTM0 configuration																								*/
	PDMA_Configuration(); /* PDMA configuration																									*/	
	EXTI_Configuration();	/* EXTI configuration																									*/	
	//NVIC_Configuration(); /* NVIC configuration                                                 */
}
