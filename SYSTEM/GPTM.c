#include "GPTM.h"
#include "Parameter.h"

/*********************************************************************************************************//**
  * @brief  Configure the GPTM.
  * @retval None
  ***********************************************************************************************************/
void GPTM_Configuration(void)
{
	TM_TimeBaseInitTypeDef TimeBaseInit;
	TM_CaptureInitTypeDef CaptureInit;
	  
	//GPTM clock ratio between timer clock(fclkin) & dead-time clock(fdts): division (/1) , fclkin = 60MHz
	TM_CKDIVConfig(HT_GPTM0,TM_CKDIV_OFF);
		
	//Count direction: count up; Count mode selection: Edge-aligned mode; 
	//Counter Reload Value 0xFFFF; Prescale: dependent on TIME_CLK_Prescaler 
	TimeBaseInit.CounterMode = TM_CNT_MODE_UP;
	TimeBaseInit.CounterReload = 0xFFFF;
	TimeBaseInit.Prescaler = TIME_CLK_Prescaler;
	TimeBaseInit.PSCReloadTime = TM_PSC_RLD_UPDATE;
	TM_TimeBaseInit(HT_GPTM0,&TimeBaseInit);
	
	//Counter reload register can not be update until a update event occurs
	TM_CRRPreloadCmd(HT_GPTM0,ENABLE);
	
	//Channel 0 capture event occurs at rising edge & Channel 0 input capture mode enable
	//CH0ICFR: TI0 inpput source is the XOR operation output (TI0XOR) of MT_CH0,MT_CH1,MT_CH2 
	//CH0 no prescaler for capture event 
	//CH0 configured as an input from TRCED
	//TI0FF = 110, fsampling = fdts/64; TI0FN = 010, N = 4; debounce time = 1.067usec * 4 = 4.268usec 
	CaptureInit.Channel = TM_CH_0;
	CaptureInit.Polarity = TM_CHP_NONINVERTED;
	CaptureInit.Selection = TM_CHCCS_TRCED;
	CaptureInit.Prescaler = TM_CHPSC_OFF;
	CaptureInit.Fsampling = TM_CHFDIV_64;
	CaptureInit.Event = TM_CHFEV_4;
	//CaptureInit.Filter = 0x62;
	TM_CaptureInit(HT_GPTM0,&CaptureInit);
		
	//The XOR operation output of the GT_CH0, GT_CH1, and GT_CH2 pins are connected to the channel 0 input TI0
	//TRCFR: slect trigger input(STI) TI0BED for counter synchronising
	//MDCFR: Slave restart mode;
	TM_HallInterfaceCmd(HT_GPTM0,ENABLE);
	TM_StiConfig(HT_GPTM0,TM_TRSEL_TI0BED);
	TM_SlaveModeConfig(HT_GPTM0,TM_SMSEL_RESTART);
		
	//Update event 1 interrupt enable; ch0 capture/compare interrupt enable
	TM_IntConfig(HT_GPTM0,TM_INT_UEV,ENABLE);
	TM_IntConfig(HT_GPTM0,TM_INT_CH0CC,ENABLE);
	
	//Master timer will generate a delay to synchronise its slave timer
	TM_TimSyncCmd(HT_GPTM0,ENABLE);
	
	//CNTCFR: UGDIS set 1 => (1)overflow & underflow will generate update PDMA request or interrupt	
	//CNTCFR: UEVDIS clear to 0 => Enable update event: (1)overflow & underflow (2) setting UEVG bit (3) slave restart mode
	TM_UEVG_IntConfig(HT_GPTM0,DISABLE);

	//GPTM timer enable
	TM_Cmd(HT_GPTM0, ENABLE);	
}

