#include "ADC.h"

/*********************************************************************************************************//**
  * @brief  Configure the ADC.
  * @retval None
  ***********************************************************************************************************/
void ADC_Configuration(void)
{
	/*******************************************************
	******************ADC0 Config***************************
	*******************************************************/
#ifdef EVB_65232
	/* ADCLK frequency is set to ADCCLK = 60/2 MHz = 30MHz;*/
	CKCU_SetADCnPrescaler(CKCU_ADCPRE_ADC0,CKCU_ADCPRE_DIV2);
	//ADC0 Regular Conversion Mode: Continuous mode; Conversion sequence length : 6; Subgroup length: 2 
  ADC_RegularGroupConfig(HT_ADC0,DISCONTINUOUS_MODE,6,2);	
	//ADC0 High Priority Conversion Mode: One shot mode; Conversion sequence length : 4; Subgroup length: 1 
  ADC_HPGroupConfig(HT_ADC0,ONE_SHOT_MODE,4,1);
	/*ADC0 Regular Conversion Sequence & channel:
	SEQ0:VDC, SEQ1:OPAO, SEQ2:EA, SEQ3:OPAO, SEQ4:EB, SEQ5:EC.
	Sampling Time: 8 + 1.5 = 9.5 ADCCLK
	A/D Conversion time: 12.5 + 9.5 = 22 ADCCLK*/
#ifdef EVB_65532
	ADC_RegularChannelConfig(HT_ADC0,0x9,0,CUR_SAMP_DELAY_CNT - 12);//CUR_SAMP_DELAY_CNT - 12
#else
	ADC_RegularChannelConfig(HT_ADC0,0x6,0,CUR_SAMP_DELAY_CNT - 12);//CUR_SAMP_DELAY_CNT - 12
#endif
	ADC_RegularChannelConfig(HT_ADC0,0xC,1,8);
	ADC_RegularChannelConfig(HT_ADC0,0x2,2,CUR_SAMP_DELAY_CNT - 12);//CUR_SAMP_DELAY_CNT - 12
	ADC_RegularChannelConfig(HT_ADC0,0xC,3,8);
	ADC_RegularChannelConfig(HT_ADC0,0x3,4,8);
	ADC_RegularChannelConfig(HT_ADC0,0x4,5,8);
	/*ADC0 High Priority Conversion Sequence & channel:
	SEQ0:TEMP., SEQ1:VDD, SEQ2:VSS, SEQ3:VDD.
	Sampling Time: 8 + 1.5 = 9.5 ADCCLK
	A/D Conversion time: 12.5 + 9.5 = 22 ADCCLK*/
#ifdef EVB_65532
	ADC_HPChannelConfig(HT_ADC0,0xB,0,8);
#else
	ADC_HPChannelConfig(HT_ADC0,0x0,0,8);
#endif
	ADC_HPChannelConfig(HT_ADC0,0XE,1,8);
	ADC_HPChannelConfig(HT_ADC0,0xD,2,8);
	ADC_HPChannelConfig(HT_ADC0,0xE,3,8);	
	//ADC0 Regular Trigger Control: MCTM CH0 or CH1 or CH2 or CH3 DMEV compare match event
	HT_ADC0->TCR |= 0x00000004;
	HT_ADC0->TSR |= 0x2C000000;
	//ADC0 High Priority Trigger Control: MCTM CH3 MEV compare match event
	HT_ADC0->HTCR |= 0x00000004;
	HT_ADC0->HTSR |= 0x1B000000;
	
	//ADC_IntConfig(HT_ADC0,ADC_INT_CYCLE_EOC,ENABLE);//Enable ADC0 regular cycle EOC interrupt
	//ADC_IntConfig(HT_ADC0,ADC_INT_HP_CYCLE_EOC,ENABLE);//Enable ADC0 high priority cycle EOC interrupt
	
	ADC_Cmd(HT_ADC0,ENABLE);
#elif defined(EVB_65240)
	/*******************************************************
	******************ADC0 Config***************************
	*******************************************************/
	/* ADCLK frequency is set to ADCCLK = 60/4 MHz = 15MHz;  14/15MHz=0.933us*/
	CKCU_SetADCnPrescaler(CKCU_ADCPRE_ADC0,CKCU_ADCPRE_DIV4);
	CKCU_SetADCnPrescaler(CKCU_ADCPRE_ADC1,CKCU_ADCPRE_DIV4);
	
	//ADC0 Regular Conversion Mode: One shot mode; Conversion sequence length : 2; Subgroup length: 1 
  ADC_RegularGroupConfig(HT_ADC0,ONE_SHOT_MODE,2,1);	
	
	//ADC0 High Priority Conversion Mode: One shot mode; Conversion sequence length : 2; Subgroup length: 1 
  ADC_HPGroupConfig(HT_ADC0,ONE_SHOT_MODE,2,1);
	
	//ADC0 Regular Conversion Sequence: ch0~ch7 , AD0SEQ0~AD0SEQ7, Sampling Time: 3 + 1.5 = 4.5 ADCCLK
	//A/D Conversion time: 12.5 + 4.5 = 17 ADCCLK
	ADC_RegularChannelConfig(HT_ADC0,0,0,3);
	ADC_RegularChannelConfig(HT_ADC0,1,1,3);
	ADC_RegularChannelConfig(HT_ADC0,2,2,3);
	ADC_RegularChannelConfig(HT_ADC0,3,3,3);
	ADC_RegularChannelConfig(HT_ADC0,4,4,3);
	ADC_RegularChannelConfig(HT_ADC0,5,5,3);
	ADC_RegularChannelConfig(HT_ADC0,6,6,3);
	//ADC_RegularChannelConfig(HT_ADC0,7,7,3);
	
	//ADC0 High Priotiry Coversion Sequence: AD0HSEQ0 = OPA0(AN8), AD0HSEQ1 = VDC(ch7);Sampling Time: 3 + 1.5 = 4.5 ADCCLK
	//A/D Conversion time: 12.5 + 4.5 = 17 ADCCLK
	ADC_HPChannelConfig(HT_ADC0,8,0,3);
	ADC_HPChannelConfig(HT_ADC0,7,1,3);
	
	//ADC0 Regular Trigger Control: Software Trigger
	ADC_RegularTrigConfig(HT_ADC0,ADC_TRIG_SOFTWARE);
	ADC_SoftwareStartConvCmd(HT_ADC0,DISABLE);
	
	//ADC0 High Priority Trigger Control: MCTM MTO Output
	ADC_HPTrigConfig(HT_ADC0,ADC_TRIG_MCTM0_MTO);
	
	/*******************************************************
	******************ADC1 Config***************************
	*******************************************************/
	//ADC0 & ADC1 both high Priority & regular conversion are cascade mode ; Delay Clock between ADC0 & ADC1 is 0x00
	HT_ADC1->CFGR |= 0x43;
		
	//ADC1 Regular Conversion Mode Register
	ADC_RegularGroupConfig(HT_ADC1,ONE_SHOT_MODE,2,1);
	
	//ADC1 High Priority Conversion Mode Register 
//	 ADC_HPGroupConfig(HT_ADC1,ONE_SHOT_MODE,2,1);  //20250922
  ADC_HPGroupConfig(HT_ADC1,ONE_SHOT_MODE,3,1);
	
	//ADC1 Regular Conversion Sequence: ch0~ch7 , AD0SEQ0~AD0SEQ7, Sampling Time: 3 + 1.5 = 4.5 ADCCLK
	//A/D Conversion time: 12.5 + 4.5 = 17 ADCCLK
	ADC_RegularChannelConfig(HT_ADC1,0,0,3);
	//ADC_RegularChannelConfig(HT_ADC1,1,1,3);
	ADC_RegularChannelConfig(HT_ADC1,2,2,3);
	ADC_RegularChannelConfig(HT_ADC1,3,3,3);
	ADC_RegularChannelConfig(HT_ADC1,4,4,3);
	ADC_RegularChannelConfig(HT_ADC1,5,5,3);
	ADC_RegularChannelConfig(HT_ADC1,6,6,3);
	ADC_RegularChannelConfig(HT_ADC1,7,7,3);
	
	//ADC1 High Priotiry Coversion Sequence: AD0HSEQ0 = OPA1(AN9), AD0HSEQ1 = MOS. TEMP.(ch1);Sampling Time: 3 + 1.5 = 4.5 ADCCLK
	//A/D Conversion time: 12.5 + 4.5 = 17 ADCCLK
	ADC_HPChannelConfig(HT_ADC1,9,0,3);
#ifdef EVB_65540
	ADC_HPChannelConfig(HT_ADC1,1,1,3);
#else
#if (MOTOR_HVPB==1)
	ADC_HPChannelConfig(HT_ADC1,6,1,3);
	ADC_HPChannelConfig(HT_ADC1,5,2,3);  //20250922
#else
	ADC_HPChannelConfig(HT_ADC1,0xC,1,3);
#endif
#endif

	//ADC1 Regular Trigger Control: Software Trigger
	ADC_RegularTrigConfig(HT_ADC1,ADC_TRIG_SOFTWARE);
	ADC_SoftwareStartConvCmd(HT_ADC1,DISABLE);
	
	//ADC1 High Priority Trigger Control: MCTM MTO Output
	ADC_HPTrigConfig(HT_ADC1,ADC_TRIG_MCTM0_MTO);

	//ADC0 & ADC1 Enable
	ADC_Cmd(HT_ADC0,ENABLE);
	ADC_Cmd(HT_ADC1,ENABLE);
	
	//Dual ADC Interrupt Enable
	HT_ADC1->DIESR = 0x00000008; 
#else
#endif
}
