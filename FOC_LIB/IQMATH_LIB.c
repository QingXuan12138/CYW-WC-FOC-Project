#include "IQmath_lib.h"

/*****************************************************
 * @fn: 
 *
 * @brief: Square root, execution time = 3.75usec 
 *
 * @param[out]: N/A
 *
 * @param[in]: N/A
 *
 * @return: N/A
*****************************************************/
unsigned int Sqrt1(unsigned int u32Data)
{
    unsigned int u32SqrtData = 0x8000, u32Comp = 0x8000;

    do
    {
        if ((u32SqrtData * u32SqrtData) > u32Data)
        {
            u32SqrtData ^= u32Comp;
        }
        u32Comp >>= 1;
        u32SqrtData |= u32Comp;
    } while (u32Comp);

    return u32SqrtData;
}

//HT32 DIV//
s32 HT32_DIV(s32 DIVIDEND, s32 DIVISOR)
{	
	s32 Quotient;
	//s32 Remainder;
	
	HT_DIV->CR = 0;
	HT_DIV->DDR = DIVIDEND;	
	HT_DIV->DSR = DIVISOR;		
	HT_DIV->CR |= 0x00000001;
	while((HT_DIV->CR & 0x8) != 0x8);		
	Quotient = HT_DIV->QTR;
	//Remainder = HT_DIV->RMR;	
	
	return Quotient;
}
