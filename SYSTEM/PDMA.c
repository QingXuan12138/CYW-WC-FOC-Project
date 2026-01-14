#include "PDMA.h"

void PDMA_UART_TX_RESET(void)
{
	PDMACH_InitTypeDef PDMACH_TxStructure;
	
#ifdef EVB_65240
#if (CFAN_EVB_65240 == 1)	
	PDMACH_TxStructure.PDMACH_SrcAddr = (u32)debugp1.RFRECEIVE_TX_BUFFER;
  PDMACH_TxStructure.PDMACH_DstAddr = (u32)&HT_UART0->DR;
  PDMACH_TxStructure.PDMACH_BlkCnt = RFRECEIVE_TX_BUFFER_SIZE ;
#else
	PDMACH_TxStructure.PDMACH_SrcAddr = (u32)debugp1.Debug_BUF;
  PDMACH_TxStructure.PDMACH_DstAddr = (u32)&HT_UART0->DR;
  PDMACH_TxStructure.PDMACH_BlkCnt = TX_BUFFER_SIZE ;
#endif
#elif defined(EVB_65232)
	PDMACH_TxStructure.PDMACH_SrcAddr = (u32)debugp1.Debug_BUF;
  PDMACH_TxStructure.PDMACH_DstAddr = (u32)&HT_UART0->DR;
  PDMACH_TxStructure.PDMACH_BlkCnt = TX_BUFFER_SIZE ;
#else
#endif	
  PDMACH_TxStructure.PDMACH_BlkLen = 1;
	PDMACH_TxStructure.PDMACH_DataSize = WIDTH_8BIT;
  PDMACH_TxStructure.PDMACH_Priority = H_PRIO;
  PDMACH_TxStructure.PDMACH_AdrMod = SRC_ADR_LIN_INC | DST_ADR_FIX;//| AUTO_RELOAD
	PDMA_Config(PDMA_UART0_TX, &PDMACH_TxStructure);
	
	PDMA_EnaCmd(PDMA_UART0_TX, ENABLE);
}

void PDMA_USART_TX_RESET(void)
{
	PDMACH_InitTypeDef PDMACH_TxStructure;
	
	PDMACH_TxStructure.PDMACH_SrcAddr = (u32)debugp1.Debug_BUF;
  PDMACH_TxStructure.PDMACH_DstAddr = (u32)&HT_USART0->DR;
  PDMACH_TxStructure.PDMACH_BlkCnt = TX_BUFFER_SIZE ;
  PDMACH_TxStructure.PDMACH_BlkLen = 1;
	PDMACH_TxStructure.PDMACH_DataSize = WIDTH_8BIT;
  PDMACH_TxStructure.PDMACH_Priority = H_PRIO;
  PDMACH_TxStructure.PDMACH_AdrMod = SRC_ADR_LIN_INC | DST_ADR_FIX;//| AUTO_RELOAD
	PDMA_Config(PDMA_USART0_TX, &PDMACH_TxStructure);
	
	PDMA_EnaCmd(PDMA_USART0_TX, ENABLE);
}

void PDMA_UART_RX_RESET(void)
{
	PDMACH_InitTypeDef PDMACH_RxStructure;

#ifdef EVB_65240
#if (CFAN_EVB_65240 == 1)	
	PDMACH_RxStructure.PDMACH_SrcAddr = (u32)&HT_UART0->DR;
  PDMACH_RxStructure.PDMACH_DstAddr = (u32)debugp1.RFRECEIVE_RX_BUFFER;
  PDMACH_RxStructure.PDMACH_BlkCnt = RFRECEIVE_RX_BUFFER_SIZE;
#else
	PDMACH_RxStructure.PDMACH_SrcAddr = (u32)&HT_UART0->DR;
  PDMACH_RxStructure.PDMACH_DstAddr = (u32)debugp1.RX_DEBUG_BUF;
  PDMACH_RxStructure.PDMACH_BlkCnt = RX_BUFFER_SIZE;
#endif
#elif defined(EVB_65232)
	PDMACH_RxStructure.PDMACH_SrcAddr = (u32)&HT_UART0->DR;
  PDMACH_RxStructure.PDMACH_DstAddr = (u32)debugp1.RX_DEBUG_BUF;
  PDMACH_RxStructure.PDMACH_BlkCnt = RX_BUFFER_SIZE;
#else
#endif
  PDMACH_RxStructure.PDMACH_BlkLen = 1;
  PDMACH_RxStructure.PDMACH_DataSize = WIDTH_8BIT;
  PDMACH_RxStructure.PDMACH_Priority = M_PRIO;
  PDMACH_RxStructure.PDMACH_AdrMod = SRC_ADR_FIX | DST_ADR_LIN_INC;
	PDMA_Config(PDMA_UART0_RX, &PDMACH_RxStructure);
	PDMA_IntConfig(PDMA_CH2, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	
	PDMA_EnaCmd(PDMA_UART0_RX, ENABLE);
}

void PDMA_USART_RX_RESET(void)
{
	PDMACH_InitTypeDef PDMACH_RxStructure;

	PDMACH_RxStructure.PDMACH_SrcAddr = (u32)&HT_USART0->DR;
  PDMACH_RxStructure.PDMACH_DstAddr = (u32)debugp1.RX_DEBUG_BUF;
  PDMACH_RxStructure.PDMACH_BlkCnt = RX_BUFFER_SIZE;
  PDMACH_RxStructure.PDMACH_BlkLen = 1;
  PDMACH_RxStructure.PDMACH_DataSize = WIDTH_8BIT;
  PDMACH_RxStructure.PDMACH_Priority = M_PRIO;
  PDMACH_RxStructure.PDMACH_AdrMod = SRC_ADR_FIX | DST_ADR_LIN_INC;
	PDMA_Config(PDMA_USART0_RX, &PDMACH_RxStructure);
	PDMA_IntConfig(PDMA_CH0, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	
	PDMA_EnaCmd(PDMA_USART0_RX, ENABLE);
}

void PDMA_Configuration(void)
{
	//UART TX
	PDMA_IntConfig(PDMA_CH3, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	PDMA_UART_TX_RESET();

	
	//UART RX	
	PDMA_IntConfig(PDMA_CH2, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	PDMA_UART_RX_RESET();
	
	//USART TX
	PDMA_IntConfig(PDMA_CH1, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	PDMA_USART_TX_RESET();
	
	//USART RX
	PDMA_IntConfig(PDMA_CH0, PDMA_INT_GE | PDMA_INT_TC, ENABLE);
	PDMA_USART_RX_RESET();
}

