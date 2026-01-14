#include "OPA.h"

u16 OFR_TEMP= 0;

/*********************************************************************************************************//**
  * @brief  Configure the OPA.
  * @retval None
  ***********************************************************************************************************/
void OPA_Configuration(void)
{
#ifdef EVB_65232
	/*u8 k=0;
	u8 OPnO_Buffer;
	u16 OPA_VOS1;
	u16 OPA_VOS2;
	
	HT_OPA0->CR = 0x9C3A0000;
	//Enable OPA
	HT_OPA0->CR |= 0x00000001;
	//OPA Calibration
	//Step 1 set(OnOFM=1)&&(OnRSP=1)
	HT_OPA0->OFR = 0;
	HT_OPA0->OFR |= 0xC0;
	//Step 2 set(OnOF[4:0]=00000),then read OPnO bit
	HT_OPA0->OFR &= 0xE0;
	for(k=0;k<100;k++){
	}
	OPnO_Buffer = (HT_OPA0->CR & 0x080);
	//Step 3 set(OnOF[4:0]=OnOF+1),if OPnO bit is changed, record the data as VOS1
	while((HT_OPA0->CR & 0x080) == OPnO_Buffer){
		HT_OPA0->OFR +=1;
	}	
	OPA_VOS1 = (HT_OPA0->OFR & 0x1F);
	//Step 4 set(OnOF[4:0]=11111),then read OPnO bit
	HT_OPA0->OFR |= 0x1F;
	for(k=0;k<100;k++){
	}
	OPnO_Buffer = (HT_OPA0->CR & 0x080);
	//Step 5 set(OnOF[4:0]=OnOF-1),if OPnO bit is changed, record the data as VOS2	
	while((HT_OPA0->CR & 0x080) == OPnO_Buffer){
		HT_OPA0->OFR -=1;
	}
	OPA_VOS2 = (HT_OPA0->OFR & 0x1F);
	//Step 6 VOS=(VOS1+VOS2)/2, restore it to OnOF[4:0]
	HT_OPA0->OFR = (OPA_VOS1 + OPA_VOS2)>>1;

	
	HT_OPA0->OFR &= 0x1F;	
	HT_OPA0->VALR = 0;
	HT_OPA0->CR = 0x9C3A0000;	
	HT_OPA0->CR |= 0x00000009;	
	
	OFR_TEMP = HT_OPA0->OFR;*/
	
	HT_OPA0->CR = 0x9C3A0000;	
	HT_OPA0->CR |= 0x00000009;
#elif defined(EVB_65240)
	HT_OPA0->CR = 0x9C3A0000;
	HT_OPA0->CR |= 0x00000001;	
	
	HT_OPA1->CR = 0x9C3A0000;
	HT_OPA1->CR |= 0x00000001;
#else
#endif
}
