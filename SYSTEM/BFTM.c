#include "BFTM.h"
#include "Parameter.h"


/*********************************************************************************************************//**
  * @brief  Configure the GPTM.
  * @retval None
  ***********************************************************************************************************/
void BFTM0_Configuration(void)
{
	//Config CMP value
	BFTM_SetCompare(HT_BFTM0, BFTM_CMP_VAL);	
	
	//Compare match interrupt enable
	BFTM_IntConfig(HT_BFTM0,ENABLE);	
	
	//BFTM enable
	BFTM_EnaCmd(HT_BFTM0,ENABLE);	
}

void BFTM1_Configuration(void)
{
	//Config CMP value
	BFTM_SetCompare(HT_BFTM1, 0xFFFFFFFF);	
	
	//Compare match interrupt enable
	//BFTM_IntConfig(HT_BFTM1,ENABLE);	
	
	//BFTM enable
	//BFTM_EnaCmd(HT_BFTM1,ENABLE);	
}

void BFTM_Configuration(void)
{
	BFTM0_Configuration();
	BFTM1_Configuration();
}

