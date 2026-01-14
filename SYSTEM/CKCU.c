#include "CKCU.h"

/*********************************************************************************************************//**
  * @brief  Configure the system clocks.
  * @retval None
  ***********************************************************************************************************/
void CKCU_Configuration(void)
{
  CKCU_PeripClockConfig_TypeDef CKCUClock;
	
	/*--------------------------------------------------------------------------------------------------------*/
  /* APB Peripheral 0 Enable                                                                                */
  /* - CKCU_APBEN0_I2C, CKCU_APBEN0_SPI, CKCU_APBEN0_USART, CKCU_APBEN0_UART, CKCU_APBEN0_AFIO,             */
  /* - CKCU_APBEN0_EXTI                                                                                     */
  /*--------------------------------------------------------------------------------------------------------*/
	CKCUClock.Bit.I2C0 = 1;
	CKCUClock.Bit.SPI0 = 1;
	CKCUClock.Bit.UART0 = 1;
	CKCUClock.Bit.USART0 = 1;
	CKCUClock.Bit.AFIO = 1;
	CKCUClock.Bit.EXTI = 1;
	
  /*--------------------------------------------------------------------------------------------------------*/
  /* APB Peripheral 1 Enable                                                                                */
  /* - CKCU_APBEN1_MCTM,  CKCU_APBEN1_WDTR,   CKCU_APBEN1_BKPR,   CKCU_APBEN1_GPTM, CKCU_APBEN1_BFTM0,      */
  /* - CKCU_APBEN1_BFTM1, CKCU_APBEN1_CMP0_2, CKCU_APBEN1_OPA0_1, CKCU_APBEN1_ADC0, CKCU_APBEN1_ADC1,       */
  /* - CKCU_APBEN1_SCTM0, CKCU_APBEN1_SCTM1,  CKCU_APBEN1_SCTM2,  CKCU_APBEN1_SCTM3                         */
  /*--------------------------------------------------------------------------------------------------------*/
	CKCUClock.Bit.MCTM0 = 1;
	CKCUClock.Bit.WDT = 1;
	CKCUClock.Bit.BKP = 1; 
	CKCUClock.Bit.GPTM0 = 1;
	CKCUClock.Bit.BFTM0 = 1;
	CKCUClock.Bit.BFTM1 = 1;
	CKCUClock.Bit.CMP = 1;
	CKCUClock.Bit.OPA = 1;
	CKCUClock.Bit.ADC0 = 1;
	CKCUClock.Bit.ADC1 = 1;
	CKCUClock.Bit.SCTM0 = 1;
	CKCUClock.Bit.SCTM1 = 1;
	CKCUClock.Bit.SCTM2 = 1;
	CKCUClock.Bit.SCTM3 = 1;
	
	
  /*--------------------------------------------------------------------------------------------------------*/
  /* AHB Peripheral Enable                                                                                  */
  /* - CKCU_AHBEN_PDMA, CKCU_AHBEN_CKREF, CKCU_AHBEN_CRC, CKCU_AHBEN_PA, CKCU_AHBEN_PB, CKCU_AHBEN_PC,      */
  /* - CKCU_AHBEN_DIVIDER                                                                                   */
  /*--------------------------------------------------------------------------------------------------------*/
	CKCUClock.Bit.PDMA = 1;
	CKCUClock.Bit.CKREF = 1;
	CKCUClock.Bit.CRC = 1;
	CKCUClock.Bit.PA = 1;
	CKCUClock.Bit.PB = 1;
	CKCUClock.Bit.PC = 1;
	CKCUClock.Bit.DIV = 1;
	
	//Enable APB0, APB1, AHB Clock
	CKCU_PeripClockConfig(CKCUClock,ENABLE);
	
#if (ENABLE_CKOUT == 1)
  CKOUTConfig();
#endif
}
