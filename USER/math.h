
#ifndef __GFL_MATH_H__
#define __GFL_MATH_H__
    
#include "ht32f65240.h"

typedef  int16_t	q15_t;
typedef  int32_t	q31_t;

typedef  long long  q63_t;
	
#define divSQRT_3	(s16) 0x49E6    /* 1/sqrt(3) in q1.15 format=0.5773315*/

#define  _Q15(x) (int32_t) ((x) * 32768.0L)
#define _FQ(x)  _Q15(x)	

#define PI 3.14159265358979	

/*Q15 format multiplication */
#define Cymc_GFL_Mul_Q15(x, y) (q15_t)(((q15_t)(x) * (q15_t)(y)) >> 15)
/*Q15 format division*/
#define Cymc_GFL_Div_Q15(x, y) (q15_t)((q15_t)((x) << 15) / (q15_t)(y))
	
extern void Cymc_GFL_SinCosCal_Q15(q15_t theta,  q15_t *Sine,  q15_t *Cosine);
extern q15_t Cymc_GFL_Atan2_Q15(q15_t y, q15_t x);


#endif /* __CYMC_GFL_MATH_H__ */
/* [] END OF FILE */
