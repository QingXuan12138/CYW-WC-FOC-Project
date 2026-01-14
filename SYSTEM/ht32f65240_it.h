#ifndef _HT32F65240_IT_H_
#define _HT32F65240_IT_H_

#include "ht32f5xxxx_01.h"
typedef struct
{
    unsigned char BFTM0_ISRF : 1;
		unsigned char EXTI9_ISRF : 1;
		unsigned char Reverse : 6;
}INTERRUPT_FLAG_BIT;

typedef union
{
    INTERRUPT_FLAG_BIT bits;
    unsigned char all;
}INTERRUPT_FLAG;

typedef struct
{
	INTERRUPT_FLAG ISRFlag;
}ISR_PARA;

extern ISR_PARA isrpara1;
extern void Init_ISR_FUN_PARA(void);

#endif

