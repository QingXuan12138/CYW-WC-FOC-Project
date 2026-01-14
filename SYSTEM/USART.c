#include "USART.h"

/*********************************************************************************************************//**
  * @brief  Configure the USART.
  * @retval None
  ***********************************************************************************************************/
void USART_Configuration(void)
{
  USART_InitTypeDef USART_InitStructure;

  USART_InitStructure.USART_BaudRate = USART_BAUDRATE;
  USART_InitStructure.USART_WordLength = USART_WORDLENGTH_8B;
  USART_InitStructure.USART_StopBits = USART_STOPBITS_1;
  USART_InitStructure.USART_Parity = USART_PARITY_NO;
  USART_InitStructure.USART_Mode = USART_MODE_NORMAL;
  USART_Init(HT_USART0, &USART_InitStructure);
	USART_TXTLConfig(HT_USART0,USART_TXTL_00);
	USART_RXTLConfig(HT_USART0,USART_RXTL_01);

#if (USART_DATA_BRIDGE == 1)
	USART_PDMACmd(HT_USART0, USART_PDMAREQ_TX, ENABLE);
	USART_PDMACmd(HT_USART0, USART_PDMAREQ_RX, ENABLE);
	USART_TxCmd(HT_USART0, ENABLE);
  USART_RxCmd(HT_USART0, ENABLE);
#else
	USART_PDMACmd(HT_USART0, USART_PDMAREQ_TX, DISABLE);
	USART_PDMACmd(HT_USART0, USART_PDMAREQ_RX, DISABLE);
	USART_TxCmd(HT_USART0, DISABLE);
  USART_RxCmd(HT_USART0, DISABLE);
#endif
}

/*********************************************************************************************************//**
  * @brief  Configure the UART.
  * @retval None
  ***********************************************************************************************************/
void UART_Configuration(void)
{
  USART_InitTypeDef USART_InitStructure;

  USART_InitStructure.USART_BaudRate = UART_BAUDRATE;
  USART_InitStructure.USART_WordLength = USART_WORDLENGTH_8B;
  USART_InitStructure.USART_StopBits = USART_STOPBITS_1;
  USART_InitStructure.USART_Parity = USART_PARITY_NO;
  USART_InitStructure.USART_Mode = USART_MODE_NORMAL;
  USART_Init(HT_UART0, &USART_InitStructure);

//#if (UART_DATA_BRIDGE == 1)  //20250922
	USART_PDMACmd(HT_UART0, USART_PDMAREQ_TX, ENABLE);
	USART_PDMACmd(HT_UART0, USART_PDMAREQ_RX, ENABLE);
  USART_TxCmd(HT_UART0, ENABLE);
  USART_RxCmd(HT_UART0, ENABLE);
//#else
//	USART_PDMACmd(HT_UART0, USART_PDMAREQ_TX, DISABLE);
//	USART_PDMACmd(HT_UART0, USART_PDMAREQ_RX, DISABLE);
//  USART_TxCmd(HT_UART0, DISABLE);
//  USART_RxCmd(HT_UART0, DISABLE);	
//#endif
}
