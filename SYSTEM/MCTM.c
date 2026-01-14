#include "MCTM.h"
#include "Parameter.h"

/*********************************************************************************************************//**
  * @brief  Configure the MCTM.
  * @retval None
  ***********************************************************************************************************/
void MCTM_Configuration(void)
{
	TM_TimeBaseInitTypeDef MCTM_TimeBaseInitStructure; 
	TM_OutputInitTypeDef MCTM_OutputInitStructure;
		
	//MCTM clock ratio of timer clock(fclkin) & dead-time clock(fdts): division (/1), fclkin = 60MHz
	TM_CKDIVConfig(HT_MCTM0,TM_CKDIV_OFF);
	
	//Prescale: off; CRR: PWM_PRESCALER; REPR: MCTM_REPR
	//Count mode selection: Center-aligned mode; 
	MCTM_TimeBaseInitStructure.Prescaler 					= 0;
  MCTM_TimeBaseInitStructure.CounterReload 			= PWM_PRESCALER;
  MCTM_TimeBaseInitStructure.RepetitionCounter 	= MCTM_REPR;
  MCTM_TimeBaseInitStructure.CounterMode 				= TM_CNT_MODE_CA3;
  MCTM_TimeBaseInitStructure.PSCReloadTime 			= TM_PSC_RLD_UPDATE;
  TM_TimeBaseInit(HT_MCTM0, &MCTM_TimeBaseInitStructure);
		
	//ch0~ch3: Output function enable; PWM mode 1 
	//ch0~ch3 output polarity setting
#ifdef EVB_65232
	MCTM_OutputInitStructure.OutputMode		= TM_OM_ASYMMETRIC_PWM1;
	MCTM_OutputInitStructure.Control			= TM_CHCTL_ENABLE;
	MCTM_OutputInitStructure.ControlN			= TM_CHCTL_ENABLE;
#else
	MCTM_OutputInitStructure.OutputMode		= TM_OM_FORCED_INACTIVE;
	MCTM_OutputInitStructure.Control			= TM_CHCTL_DISABLE;
	MCTM_OutputInitStructure.ControlN			= TM_CHCTL_ENABLE;
#endif


#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	MCTM_OutputInitStructure.Polarity			= TM_CHP_NONINVERTED;
	MCTM_OutputInitStructure.PolarityN		= TM_CHP_INVERTED;
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	MCTM_OutputInitStructure.Polarity			= TM_CHP_NONINVERTED;
	MCTM_OutputInitStructure.PolarityN		= TM_CHP_NONINVERTED;
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	MCTM_OutputInitStructure.Polarity			= TM_CHP_INVERTED;
	MCTM_OutputInitStructure.PolarityN		= TM_CHP_NONINVERTED;
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	MCTM_OutputInitStructure.Polarity			= TM_CHP_INVERTED;
	MCTM_OutputInitStructure.PolarityN		= TM_CHP_INVERTED;
#endif

#ifdef EVB_65232
	MCTM_OutputInitStructure.Channel			= TM_CH_0;
	MCTM_OutputInitStructure.Compare			= 0;
	MCTM_OutputInitStructure.AsymmetricCompare = ITSAMP_DUTY + ITSAMP_DUTY;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_1;
	MCTM_OutputInitStructure.Compare			= ITSAMP_DUTY; 
	MCTM_OutputInitStructure.AsymmetricCompare = ITSAMP_DUTY;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_2;
	MCTM_OutputInitStructure.Compare			= ITSAMP_DUTY + ITSAMP_DUTY; 
	MCTM_OutputInitStructure.AsymmetricCompare = 0;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_3;
	MCTM_OutputInitStructure.Compare			= PWM_PRESCALER>>1; 
	MCTM_OutputInitStructure.AsymmetricCompare = 1;
#else
	MCTM_OutputInitStructure.Channel			= TM_CH_0;
	MCTM_OutputInitStructure.Compare			= 0; 
	MCTM_OutputInitStructure.AsymmetricCompare = 0;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_1;
	MCTM_OutputInitStructure.Compare			= 0; 
	MCTM_OutputInitStructure.AsymmetricCompare = 0;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_2;
	MCTM_OutputInitStructure.Compare			= 0; 
	MCTM_OutputInitStructure.AsymmetricCompare = 0;
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	MCTM_OutputInitStructure.Channel			= TM_CH_3;
	MCTM_OutputInitStructure.Compare			= 0; 
	MCTM_OutputInitStructure.AsymmetricCompare = 0;
#endif
	TM_OutputInit(HT_MCTM0, &MCTM_OutputInitStructure);
	
	// set CHOSSR; when inactive,MT_CHxO/MT_CHxNO output enabled with their inactive level
	HT_MCTM0->CHBRKCTR &= (~(0x00200000));
	HT_MCTM0->CHBRKCTR |= ((0x00200000));
	
	//Shadow register enable for CRR
	TM_CRRPreloadCmd(HT_MCTM0,ENABLE);
	
	
	//Shadow register enable for CH0CCR, CH1CCR, CH2CCR, CH3CCR
	TM_CHCCRPreloadConfig(HT_MCTM0,TM_CH_0,ENABLE);
	TM_CHCCRPreloadConfig(HT_MCTM0,TM_CH_1,ENABLE);
	TM_CHCCRPreloadConfig(HT_MCTM0,TM_CH_2,ENABLE);
	TM_CHCCRPreloadConfig(HT_MCTM0,TM_CH_3,ENABLE);
	
	
	//Break event interrupt enable
	//TM_IntConfig(HT_MCTM0,TM_INT_BRKEV,ENABLE);
#ifdef EVB_65232
	TM_IntConfig(HT_MCTM0,TM_INT_UEV,ENABLE);
#endif

	//Master mode selection: update mode
	TM_MMSELConfig(HT_MCTM0,TM_MMSEL_UPDATE);
	
	//Master timer will generate a delay to synchronise its slave timer
	TM_TimSyncCmd(HT_MCTM0,ENABLE);
	
	//Enable the channels main output of the MCTM.
  //MCTM_CHMOECmd(HT_MCTM0,ENABLE);	

	//Enable MCTM Timer
	TM_Cmd(HT_MCTM0,ENABLE);	
}	

