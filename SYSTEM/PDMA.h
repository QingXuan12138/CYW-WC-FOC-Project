#ifndef _PDMA_H_
#define _PDMA_H_

#include "ht32f5xxxx_01.h"
#include "Debug.h"

extern void PDMA_Configuration(void);
extern void PDMA_UART_TX_RESET(void);
extern void PDMA_USART_TX_RESET(void);
extern void PDMA_UART_RX_RESET(void);
extern void PDMA_USART_RX_RESET(void);

#endif
