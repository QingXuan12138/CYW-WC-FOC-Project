#ifndef _USER_H_
#define _USER_H_

#include "ht32f5xxxx_01.h"
#include "foc_lib.h"
#include "RFCtrl.h"

typedef struct{
	u16 ADC_NEW_VAL;
	u32 ADC_SUM;
	u16 ADC_VAL[8];
	u8  ADC_ARRAY_CNT;
	u16 ADC_MOVA_VAL;
}ADC_MOVAVG_PARA;

extern void InitUserPara(void);
extern void UserFunction(void);


//20250925
extern void USART_SendData_Direct(uint8_t data);  // 添加这个声明

#endif

