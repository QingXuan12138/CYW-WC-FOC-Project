#include "Hallbase.h"

/**********************************************
* Function Name :	GetTimer1Cnt
* Description :
*
**********************************************/
u16 GetTimerCnt(void)
{
	u16 timer_cnt;
	timer_cnt = HT_GPTM0->CH0CCR;
	return timer_cnt;
}

/**********************************************
* Function Name :	GetHallCode
* Description :		
*
**********************************************/
u8 Capture_HallValue(void)
{
	u8 Hall_Code;
#ifdef EVB_65532
	Hall_Code = ((GPIO_ReadInData(HT_GPIOB) & 0x00C0)>>6)| ((GPIO_ReadInData(HT_GPIOB) & 0x0100)>>6);
#else
	Hall_Code = ((GPIO_ReadInData(HT_GPIOA) & 0x0C00)>>9)| ((GPIO_ReadInData(HT_GPIOA) & 0x0100)>>8);
#endif
	return Hall_Code;
}

/**********************************************
* Function Name :	HallErrDet
* Description :		Detect the error of hall code sequence
*
**********************************************/
void HallErrDet(void)
{
	signed char sec_diff;
	
	sec_diff = focdataindex16.hpara1.Sector - focdataindex16.hpara1.LastSector[0];
	
	if(focdataindex16.hpara1.HallErrDetEnFlag){
		if((sec_diff == 1) || (sec_diff == -1) || (sec_diff == -5) || (sec_diff == 5) || (sec_diff == 0)){
			focdataindex16.hpara1.HallErrFlag = 0;
		}
		else{
			focdataindex16.hpara1.HallErrFlag = 1;
		}
	}
	
	if(focdataindex16.hpara1.Sector == 0){
		focdataindex16.hpara1.HallErrFlag = 1;
	}
}

/**********************************************
* Function Name :	HallCodeChangedEvent
* Description :		Execute the function when Hall code changed.
*
**********************************************/
void HallCodeChangedEvent(void)
{
	u16 timer_cnt;
	
	if(++focdataindex16.hpara1.TimerCap_cnt >= 2)
	{
		focdataindex16.hpara1.TimerCap_cnt = 2;
#if (TIMER_CAP_MODE == MODE_CAP180)
		focdataindex16.hpara1.HallChangeCnt++;
		timer_cnt = GetTimerCnt();
		if(focdataindex16.hpara1.HallChangeCnt >= HALLCHG_CYCLE_GETTIMER){
			focdataindex16.hpara1.HallChangeCnt = HALLCHG_CYCLE_GETTIMER;
			timer_cnt = GetTimerCnt();
			focdataindex16.hpara1.transPeriod_temp = timer_cnt + focdataindex16.hpara1.timer_cnt_buf[0] + focdataindex16.hpara1.timer_cnt_buf[1];
			focdataindex16.hpara1.transPeriod = focdataindex16.hpara1.transPeriod_temp;
			focdataindex16.hpara1.transPeriod_temp  = 0;
		}
		focdataindex16.hpara1.timer_cnt_buf[1] = focdataindex16.hpara1.timer_cnt_buf[0];
		focdataindex16.hpara1.timer_cnt_buf[0] = timer_cnt;
#elif (TIMER_CAP_MODE == MODE_CAP360)
		focdataindex16.hpara1.HallChangeCnt++;
		timer_cnt = GetTimerCnt();
		if(focdataindex16.hpara1.HallChangeCnt >= HALLCHG_CYCLE_GETTIMER){
			focdataindex16.hpara1.HallChangeCnt = HALLCHG_CYCLE_GETTIMER;
			timer_cnt = GetTimerCnt();
			focdataindex16.hpara1.transPeriod_temp = timer_cnt + focdataindex16.hpara1.timer_cnt_buf[0] + focdataindex16.hpara1.timer_cnt_buf[1]\
			+ focdataindex16.hpara1.timer_cnt_buf[2] + focdataindex16.hpara1.timer_cnt_buf[3] + focdataindex16.hpara1.timer_cnt_buf[4];
			focdataindex16.hpara1.transPeriod = focdataindex16.hpara1.transPeriod_temp;
			focdataindex16.hpara1.transPeriod_temp  = 0;
		}
		focdataindex16.hpara1.timer_cnt_buf[4] = focdataindex16.hpara1.timer_cnt_buf[3];
		focdataindex16.hpara1.timer_cnt_buf[3] = focdataindex16.hpara1.timer_cnt_buf[2];
		focdataindex16.hpara1.timer_cnt_buf[2] = focdataindex16.hpara1.timer_cnt_buf[1];
		focdataindex16.hpara1.timer_cnt_buf[1] = focdataindex16.hpara1.timer_cnt_buf[0];
		focdataindex16.hpara1.timer_cnt_buf[0] = timer_cnt;
#else
	
#endif
	}
	focdataindex16.hpara1.Hall_Code = Capture_HallValue();
	focdataindex16.hpara1.Sector = GetSector(&focdataindex16.hpara1);
	MotorDirectionDetect(&focdataindex16.hpara1);
	GetRealRotorAngle(&focdataindex16.hpara1);
	
	//Hall Code Error Detection
	if(focdataindex16.hpara1.HallErrDetEnFlag){
		HallErrDet();
	}
}

/**********************************************
* Function Name :	TimerOverflowEvent
* Description :	Timer overflow event function
*
**********************************************/
void TimerOverflowEvent()
{
	  // period 0.26214 sec	
    focdataindex16.hpara1.LastRotateDirection = Unknow;
    focdataindex16.hpara1.CurRotateDirection = Unknow;
    focdataindex16.hpara1.transPeriod = 0xFFFF;
		//
		focdataindex16.hpara1.TimerCap_cnt = 0;	
		focdataindex16.hpara1.HallChangeCnt = 0;
		focdataindex16.hpara1.transPeriod_temp  = 0;	
}
