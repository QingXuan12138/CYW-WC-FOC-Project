/*********************************************************************************************************//**
 * @file    IP/Example/ht32f65240_it.c
 * @version V1.00
 * @date    03/25/2015
 * @brief   This file provides all interrupt service routine.
 *************************************************************************************************************
 *
 * <h2><center>Copyright (C) 2015 Holtek Semiconductor Inc. All rights reserved</center></h2>
 *
 ************************************************************************************************************/

/* Includes ------------------------------------------------------------------------------------------------*/
#include "ht32f5xxxx_01.h"
#include "foc_lib.h"
#include "Debug.h"
#include "ht32f65240_it.h"
#include "PDMA.h"
#include "ProtectUnit.h"



ISR_PARA isrpara1;

u8 bftm0_cnt = 0;

void ITDelay(u32 count)
{while(count--);}

/**/
void Init_ISR_FUN_PARA(void)
{
	isrpara1.ISRFlag.all = 0x00;
}
/**/

/*********************************************************************************************************//**
 * @brief   This function handles NMI exception.
 * @retval  None
 ************************************************************************************************************/
void NMI_Handler(void)
{
}

/*********************************************************************************************************//**
 * @brief   This function handles Hard Fault exception.
 * @retval  None
 ************************************************************************************************************/
void HardFault_Handler(void)
{
  while (1){
		//Stop Motor Driving
		PwmFreeRun(&pu);//Turn off all switches
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles SVCall exception.
 * @retval  None
 ************************************************************************************************************/
void SVC_Handler(void)
{
}

/*********************************************************************************************************//**
 * @brief   This function handles PendSVC exception.
 * @retval  None
 ************************************************************************************************************/
void PendSV_Handler(void)
{
}

/*********************************************************************************************************//**
 * @brief   This function handles SysTick Handler.
 * @retval  None
 ************************************************************************************************************/
void SysTick_Handler(void)
{
	
}

/*********************************************************************************************************//**
 * @brief   This function handles Low Voltage & Brown-out Detection interrupt.
 * @retval  None
 ************************************************************************************************************/
//void LVD_BOD_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles RTC interrupt.
 * @retval  None
 ************************************************************************************************************/
//void RTC_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles FLASH interrupt.
 * @retval  None
 ************************************************************************************************************/
//void FLASH_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles Wake-up interrupt.
 * @retval  None
 ************************************************************************************************************/
//void EVWUP_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles EXTI0-1 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void EXTI0_1_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles EXTI2-3 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void EXTI2_3_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles EXTI4-9 interrupt.
 * @retval  None
 ************************************************************************************************************/
void EXTI4_9_IRQHandler(void)
{
	//PB9 external interrupt negative edge detection
	if(EXTI_GetEdgeStatus(EXTI_CHANNEL_9,EXTI_EDGE_NEGATIVE)){
		EXTI_ClearEdgeFlag(EXTI_CHANNEL_9);
		isrpara1.ISRFlag.bits.EXTI9_ISRF = 1;
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles EXTI10-15 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void EXTI10_15_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles ADC0 interrupt.
 * @retval  None
 ************************************************************************************************************/
void ADC0_IRQHandler(void)
{
}

/*********************************************************************************************************//**
 * @brief   This function handles ADC1 interrupt.
 * @brief   Run BLDC FOC function.
 * @retval  None
 ************************************************************************************************************/
#pragma arm section code = "ADC_INT_CODE"
void ADC1_IRQHandler(void)
{
#ifdef EVB_65240
	//ADC0 & ADC1 Conversion END
	if ((HT_ADC1->DIESR & 0x00000002) != RESET)												//Dual ADC high priority end of conversion interrupt status.
	{
			HT_ADC1->DIESR |= 0x00000001;
				
			//Position(Electrical estimated theta) & Speed(Electrical frequency) estimator base on hall sensor
#if HALL_CTRL
			HallSensorBased_PosEstimation(&focdataindex16.hpara1);
#endif
			focdataindex15.cursamp1.IABUF = (u16)HT_ADC1->HDR[0]; 				//Push current Ia ADC value to current buffer.
			focdataindex15.cursamp1.IBBUF = (u16)HT_ADC0->HDR[0]; 				//Push current Ib ADC value to current buffer.
			pu.Vdc12BitAdcLpf.i_In = (u16)HT_ADC0->HDR[1]; 								//Push VDC ADC value to data buffer.
			pu.OTP12BitAdcLpf.i_In = (u16)HT_ADC1->HDR[1]; 								//Push MOS. TEMP. ADC value to data buffer.
#ifdef SLESS_CTRL
			focdataindex12.posest_smc1.VBus_value = (u16)HT_ADC0->HDR[1]; //Push VDC ADC value to sliding mode observer's data buffer.
#endif
			focdataindex2.mCtrlp1.pow_lim_vol_fbk = (u16)HT_ADC0->HDR[1];	//Push VDC ADC value to power limit control variable
			/*if(focdataindex2.mCtrlp1.mCtrlflag2.bits.ADC_EOC == 0){				//Detect calibration function process of current sampling offset whether end or not: 0 represents end
				focdataindex2.mCtrlp1.IABUF = focdataindex15.cursamp1.IABUF;//Push current Ia ADC value to calibration buffer.
				focdataindex2.mCtrlp1.IBBUF = focdataindex15.cursamp1.IBBUF;//Push current Ib ADC value to calibration buffer.
				focdataindex2.mCtrlp1.mCtrlflag2.bits.ADC_EOC = 1;
			}*/
			//FOC start
			if(focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart){						//Detect whether run FOC control function or not
				MotorCtrl();																								//FOC Control Function
			}
			//FOC end
			//Data transmission for HT32 monitor	
#if (MONITOR_EN == ENABLE_FUNCTION)
#if (FOCISR_MONITOR_EN == ENABLE_FUNCTION)	
		if(focdataindex17.focdataredpara.FOCDataReadFlag){						//Detect whether transmitt FOC date to BLDC workshop or not
			FOCDataReadFUNC();																					//Transmitt FOC date to BLDC workshop
		}
#endif
#endif
	}
#endif
}
#pragma arm section code

/*********************************************************************************************************//**
 * @brief   This function handles MCTM_BRK interrupt.
 * @retval  None
 ************************************************************************************************************/
void MCTM0_BRK_IRQHandler(void)
{
	//Break0 event interrupt 
	if(TM_GetIntStatus(HT_MCTM0,TM_INT_BRKEV))
	{
		TM_ClearFlag(HT_MCTM0,TM_INT_BRKEV);
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles MCTM_UP interrupt.
 * @retval  None
 ************************************************************************************************************/
#pragma arm section code = "MCTM_CODE"
void MCTM0_UP_IRQHandler(void)
{
	if((HT_MCTM0->INTSR & 0x00000100) != 0) //Update Event
	{
#ifdef EVB_65232		
		HT_MCTM0->INTSR &= (~0x00000100);
		focdataindex15.cursamp1.IABUF = (u16)HT_ADC0->DR[1];
		focdataindex15.cursamp1.IBBUF = (u16)HT_ADC0->DR[3];
		pu.Vdc12BitAdcLpf.i_In = (u16)HT_ADC0->DR[0];
		focdataindex2.mCtrlp1.Phase_A_vol = (u16)HT_ADC0->DR[2];
		focdataindex2.mCtrlp1.Phase_B_vol = (u16)HT_ADC0->DR[4];
		focdataindex2.mCtrlp1.Phase_C_vol = (u16)HT_ADC0->DR[5];
		pu.OTP12BitAdcLpf.i_In = (u16)HT_ADC0->HDR[0]; 								//Push MOS. TEMP. ADC value to data buffer.
#ifdef SLESS_CTRL
		focdataindex12.posest_smc1.VBus_value = HT_ADC0->DR[0]; //Push VDC ADC value to sliding mode observer's data buffer.
#endif
		focdataindex2.mCtrlp1.pow_lim_vol_fbk = HT_ADC0->DR[0];	//Push VDC ADC value to power limit control variable
#if HALL_CTRL		
		//Position(Electrical estimated theta) & Speed(Electrical frequency) estimator base on hall sensor
		HallSensorBased_PosEstimation(&focdataindex16.hpara1);
#endif
		//FOC start
		if(focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart){			//Detect whether run FOC control function or not
				MotorCtrl();																								//FOC Control Function
		}
		//FOC end
		
		//PWM control flag
		if(focdataindex2.mCtrlp1.pwm_ctrl_state == PWM_CTRL_FREE){//Turn off all switches
			if(focdataindex2.mCtrlp1.sless_state == BEMF_Brake){
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE2;
				IO_FREE();
			}
			else{
				pu.PwmFree(&pu);
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_NON;
			}
		}
		else if(focdataindex2.mCtrlp1.pwm_ctrl_state == PWM_CTRL_RUN){//Turn on all switches
			pu.PwmReturn(&pu);
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_NON;
		}
		else if(focdataindex2.mCtrlp1.pwm_ctrl_state == PWM_CTRL_FREE2){
			pu.PwmFree(&pu);
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_NON;
		}
		else if(focdataindex2.mCtrlp1.pwm_ctrl_state == PWM_CTRL_IOFREE){
			IO_FREE();
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE2;
		}
		else if(focdataindex2.mCtrlp1.pwm_ctrl_state == PWM_CTRL_IOBRAKE){
			pu.PwmBrake(&pu);
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_NON;
		}
		
		//PWM duty cycle value output to MCTM0 CHxCCR CHxACR Register
		if((HT_MCTM0->CH0ACR == 0) || (HT_MCTM0->CH1ACR == 0) || (HT_MCTM0->CH2ACR == 0)){
			HT_MCTM0->CH3ACR = 1;
			HT_MCTM0->CH3CCR = PWM_PRESCALER>>1;
		}
		else{
			HT_MCTM0->CH3ACR = 0;
			HT_MCTM0->CH3CCR = PWM_PRESCALER>>1;
		}
		
		//Data transmission for HT32 monitor
#if (MONITOR_EN == ENABLE_FUNCTION)
#if (FOCISR_MONITOR_EN == ENABLE_FUNCTION)	
		if(focdataindex17.focdataredpara.FOCDataReadFlag){						//Detect whether transmitt FOC date to BLDC workshop or not
			FOCDataReadFUNC();																					//Transmitt FOC date to BLDC workshop
		}	
#endif
#endif
#endif
	}
}
#pragma arm section code

/*********************************************************************************************************//**
 * @brief   This function handles MCTM_TR_UP2 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void MCTM0_TR_UP2_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles MCTM_CC interrupt.
 * @retval  None
 ************************************************************************************************************/
void MCTM0_CC_IRQHandler(void)
{
}

/*********************************************************************************************************//**
 * @brief   This function handles GPTM_G interrupt.
 * @retval  None
 ************************************************************************************************************/
void GPTM0_G_IRQHandler(void)
{
	//ch0 capture/compare interrupt
	if(TM_GetIntStatus(HT_GPTM0,TM_INT_CH0CC))
	{						
		TM_ClearFlag(HT_GPTM0,TM_INT_CH0CC);
#if HALL_CTRL
		HallCodeChangedEvent();//Hall code changed function
#endif
	}
	//Update event interrupt
	if(TM_GetIntStatus(HT_GPTM0,TM_INT_UEV))
	{
		TM_ClearFlag(HT_GPTM0,TM_INT_UEV);
#if HALL_CTRL
		TimerOverflowEvent();//Timer overflow function	
#endif
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles GPTM_VCLK interrupt.
 * @retval  None
 ************************************************************************************************************/
//void GPTM0_VCLK_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles Basic Function Timer 0 interrupt.
 * @retval  None
 ************************************************************************************************************/
void BFTM0_IRQHandler(void)
{
#ifdef SLESS_CTRL	
#if((ADV_STARTUP_MODE_EN == DISABLE_FUNCTION))
	s16 theta_err_temp;
#endif	
#endif
	BFTM_ClearFlag(HT_BFTM0);
	isrpara1.ISRFlag.bits.BFTM0_ISRF = 1;//BFTM0 1msec flag set
	
	if(focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart){
#ifdef SLESS_CTRL
			//Command Direction Changed Detection
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){//Speed Control	
				if(_IQmpy(focdataindex2.mCtrlp1.Spd_CMD,focdataindex2.mCtrlp1.Last_SPDCMD) < 0){
					focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 1;
				}
				focdataindex2.mCtrlp1.Last_SPDCMD = focdataindex2.mCtrlp1.Spd_CMD;	
			}
			else if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){//Torque Control
				if(_IQmpy(focdataindex2.mCtrlp1.IQ_CMD,focdataindex2.mCtrlp1.Last_IQCMD) < 0){
					focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 1;
				}
				focdataindex2.mCtrlp1.Last_IQCMD = focdataindex2.mCtrlp1.IQ_CMD;	
			}
			//Command Direction Changed Detection END
		
			//Motor Control Statemachine
			if(focdataindex2.mCtrlp1.sless_state == SLESSInit){
				SLESSInitFUNC();
			}
			else if(focdataindex2.mCtrlp1.sless_state == SpdDet){
				SpdDetFUNC();
			}
			else if(focdataindex2.mCtrlp1.sless_state == ONFLY_SPD_CHK){
				ONFLY_SPD_CHK_FUNC();
			}
			else if(focdataindex2.mCtrlp1.sless_state == Active_Brake){	
				//Active brake Iq calculation
				if(++focdataindex2.mCtrlp1.actbrake_curloop_cnt > focdataindex2.mCtrlp1.actbrake_curloop_tick){
					focdataindex2.mCtrlp1.actbrake_curloop_cnt = 0;
					if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){
						if(focdataindex2.mCtrlp1.actbrake_cur > 0){
							focdataindex2.mCtrlp1.actbrake_cur -= focdataindex2.mCtrlp1.actbrake_cur_ramp;
							if(focdataindex2.mCtrlp1.actbrake_cur<0)
								focdataindex2.mCtrlp1.actbrake_cur = 0;
						}
						else if(focdataindex2.mCtrlp1.actbrake_cur<0){
							focdataindex2.mCtrlp1.actbrake_cur += focdataindex2.mCtrlp1.actbrake_cur_ramp;
							if(focdataindex2.mCtrlp1.actbrake_cur>0)
								focdataindex2.mCtrlp1.actbrake_cur = 0;
						}
					}
					else{
						if(focdataindex12.posest_smc1.MOTOR_DIR == 0){
							focdataindex2.mCtrlp1.actbrake_cur= focdataindex2.mCtrlp1.actbrake_cur + focdataindex2.mCtrlp1.actbrake_cur_ramp;
							if(focdataindex2.mCtrlp1.actbrake_cur > focdataindex2.mCtrlp1.actbrake_cur_limit){
								focdataindex2.mCtrlp1.actbrake_cur = focdataindex2.mCtrlp1.actbrake_cur_limit;
							}
						}
						else{
							focdataindex2.mCtrlp1.actbrake_cur= focdataindex2.mCtrlp1.actbrake_cur - focdataindex2.mCtrlp1.actbrake_cur_ramp;
							if(focdataindex2.mCtrlp1.actbrake_cur < (-focdataindex2.mCtrlp1.actbrake_cur_limit)){
								focdataindex2.mCtrlp1.actbrake_cur = (-focdataindex2.mCtrlp1.actbrake_cur_limit);
							}		
						}
					}			
				}
				//Assign Id, Iq ref
				focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.actbrake_cur;
				focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
			}
			else if(focdataindex2.mCtrlp1.sless_state == Startup){
#if(ADV_STARTUP_MODE_EN == DISABLE_FUNCTION)				
				focdataindex13.IFstart1.IFcmddir = focdataindex12.posest_smc1.MOTOR_DIR;
				OPEN_LOOP_STARTUP_FUNC(&focdataindex13.IFstart1);//Rnu startup function							
				focdataindex2.mCtrlp1.EstTheta = focdataindex13.IFstart1.elec_theta;							
				if(focdataindex13.IFstart1.IFstate == IF_IFEND){//Start-up END
					if(focdataindex2.mCtrlp1.mCtrlflag3.bits.IFMode_EN == DISABLE_FUNCTION){//I/F mode disabled
						focdataindex13.IFstart1.IFstate = IF_Init;
						focdataindex2.mCtrlp1.sless_state = Startup_Trans;
					}
					else{
#ifdef EVB_65232
						focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
						pu.PwmFree(&pu);
#endif
						focdataindex2.mCtrlp1.sless_state = IFTestEND;
					}
				}
				else{
					if(focdataindex2.mCtrlp1.mCtrlflag3.bits.IFMode_EN == DISABLE_FUNCTION){
						theta_err_temp = (s16)(focdataindex12.posest_smc1.EstTheta - focdataindex2.mCtrlp1.EstTheta);
						if(focdataindex13.IFstart1.IFstate == IF_SynDelay){
							if (focdataindex12.posest_smc1.MOTOR_DIR == 0){
								if(theta_err_temp>0){
									focdataindex2.mCtrlp1.sless_state = Startup_Trans;
								}
							}
							else if(focdataindex12.posest_smc1.MOTOR_DIR == 1){
								if(theta_err_temp<0){
									focdataindex2.mCtrlp1.sless_state = Startup_Trans;
								}
							}
						}
					}	
				}
#endif
				if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Command Direction is changed
					focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;	
					focdataindex2.mCtrlp1.sless_state = SLESSIdle;		
				}
			}
			else if(focdataindex2.mCtrlp1.sless_state == Startup_Trans){
				//Startup_Trans_FUNC();
			}
			else if(focdataindex2.mCtrlp1.sless_state == Connect){
#if(CON2CLO_LINEAR_CONN_EN == ENABLE_FUNCTION)//Linear Connection
				if(focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG){
					focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG = 0;
					focdataindex12.posest_smc1.con2clo_theta_buf = focdataindex2.mCtrlp1.EstTheta;
					CON2CLO_RAMP_CALC(&focdataindex12.posest_smc1);
				}
#endif
				if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.connect_lim_time){//Connection time over limitaion
					focdataindex2.mCtrlp1.sless_cnt = 0;
					focdataindex2.mCtrlp1.sless_state = UnderSpeedError;
				}
				
				if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Command Direction is changed
					focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;
					focdataindex2.mCtrlp1.sless_cnt = 0;
					focdataindex2.mCtrlp1.sless_state = SLESSIdle;		
				}
				
				//Assign Id, Iq ref
				focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
				focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.Iq_Ref;
			}
			else if(focdataindex2.mCtrlp1.sless_state == FRONT_CLOSED_LOOP){					
				if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.front_clo_lim_time){//Front closed loop time over limitaion
					focdataindex2.mCtrlp1.sless_cnt = 0;	
					InitSLESS_SPDPID();
					SLESS_ClosedLoop_InitCur();
					if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){
						focdataindex2.mCtrlp1.Spd_Ref = focdataindex2.mCtrlp1.Spd_Fbk;
					}
					focdataindex2.mCtrlp1.sless_state = CLOSED_LOOP;
				}
				
				if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Command Direction is changed
					focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;
					focdataindex2.mCtrlp1.sless_cnt = 0;
					focdataindex2.mCtrlp1.sless_state = SLESSIdle;		
				}
				
				//Assign Id, Iq ref
				focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
				focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.Iq_Ref;
				
				/*Over speed & under speed detection*/	
				if(focdataindex2.mCtrlp1.protflag.bits.SpeedErrorEN){
					//Jump to Under speed error state:
					//Speed control:
					/*(1)(Motor speed < Under speed level)&&(Speed Reference > Under speed level)*/	
					/*(2)(Motor speed * Speed reference <0)*/
					//Torque control:
					/*(1)(Motor speed < Under speed level)&&(Iq Reference != 0)*/	
					/*(2)(Motor speed * Iq reference <0)*/
					CLO_UnderSPD_DET();
						
					//Jump to Over speed error state:
					//Motor speed > over speed level
					CLO_OVERSPD_DET();
				}
				/*Over speed & under speed detection end*/
			}
			else if(focdataindex2.mCtrlp1.sless_state == CLOSED_LOOP){
#if (SPD_CTRL_SYN_FOC == DISABLE_FUNCTION)	
				SLESS_CLO_CONTROLLER();//Speed Loop Controller
#endif
				
				if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Command Direction is changed
					if(((_IQabs(focdataindex2.mCtrlp1.Spd_Fbk)) < focdataindex2.mCtrlp1.Motor_Brake_Spd))//Motor speed < Motor brake speed level
					{
						if(++focdataindex2.mCtrlp1.sless_dirchg_mbrake_cnt> (100 * BFTM0_MS_UNIT)){
							focdataindex2.mCtrlp1.sless_dirchg_mbrake_cnt = 0;
							focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;
							focdataindex2.mCtrlp1.sless_state = SLESSIdle;	
						}
					}
				}
				
				/*Over speed & under speed detection*/	
				if(focdataindex2.mCtrlp1.protflag.bits.SpeedErrorEN){
					//Jump to Under speed error state:
					//Speed control:
					/*(1)(Motor speed < Under speed level)&&(Speed Reference > Under speed level)*/	
					/*(2)(Motor speed * Speed reference <0)*/
					//Torque control:
					/*(1)(Motor speed < Under speed level)&&(Iq Reference != 0)*/	
					/*(2)(Motor speed * Iq reference <0)*/
					CLO_UnderSPD_DET();
						
					//Jump to Over speed error state:
					//Motor speed > over speed level
					CLO_OVERSPD_DET();
				}
				/*Over speed & under speed detection end*/
			}
			//Motor Control Statemachine END
			
			//KSLF Adaptive
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.KSLFAdpt){
				focdataindex12.posest_smc1.posest_flag.bits.KSLF_AutoCALC_FLAG = 1;
			}
			else{
				focdataindex12.posest_smc1.posest_flag.bits.KSLF_AutoCALC_FLAG = 0;
			}
			
			//Theta Compensation
			//Calculate compensated value of electrical theta   
			if(focdataindex2.mCtrlp1.sless_state >= Startup){
				focdataindex2.mCtrlp1.ThetaCompPara.RealSpd = (_IQabs(focdataindex2.mCtrlp1.Spd_Fbk));
				ThetaCompFunc(&focdataindex2.mCtrlp1.ThetaCompPara);
			}
			else{
				focdataindex2.mCtrlp1.RealThetaComp = 0;
				focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp = 0;
			}	
			//GSMOPOS Adaptive
#if (GSMOPOS_ADAPTIVE_FALG)
		focdataindex12.posest_smc1.Gsmopos = (s16)(((s32)(focdataindex12.posest_smc1.Gsmopos_gain1) * (s32)(focdataindex12.posest_smc1.VBus_value)) >> 10); 
#endif
			
#endif
#ifdef HALL_CTRL
#if (SPD_CTRL_SYN_FOC == DISABLE_FUNCTION)			
		HALL_CLO_CONTROLLER();
#endif
		//Theta Compensation
		//Calculate compensated value of electrical theta   
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.ThetaComp){
			focdataindex2.mCtrlp1.ThetaCompPara.RealSpd = (_IQabs(focdataindex2.mCtrlp1.Spd_Fbk));
			ThetaCompFunc(&focdataindex2.mCtrlp1.ThetaCompPara);
		}
		else{
			focdataindex2.mCtrlp1.RealThetaComp = 0;
			focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp = 0;
		}
#endif
	}		

	//Data transmission for HT32 monitor
#if (MONITOR_EN == ENABLE_FUNCTION)
#if (FOCISR_MONITOR_EN == DISABLE_FUNCTION)	
	if(focdataindex17.focdataredpara.FOCDataReadFlag){						//Detect whether transmitt FOC date to BLDC workshop or not
		FOCDataReadFUNC();																					//Transmitt FOC date to BLDC workshop
	}	
#endif
#endif
}

/*********************************************************************************************************//**
 * @brief   This function handles Basic Function Timer 1 interrupt.
 * @retval  None
 ************************************************************************************************************/
void BFTM1_IRQHandler(void)
{
	BFTM_ClearFlag(HT_BFTM1);
	focdataindex2.mCtrlp1.IPDpara.IPD_Time_Out_Flag = 1;
}

/*********************************************************************************************************//**
 * @brief   This function handles CMP0 interrupt.
 * @retval  None
 ************************************************************************************************************/
void CMP0_IRQHandler(void)
{
	if(CMP_GetFlagStatus(HT_CMP0, CMP_FLAG_RE))
	{
		focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[focdataindex2.mCtrlp1.IPDpara.ipdphasenumber] = BFTM_GetCounter(HT_BFTM1);//Get BFTM1 Counter
		BFTM_EnaCmd(HT_BFTM1,DISABLE);//Disable BFTM1
		BFTM_SetCounter(HT_BFTM1,0x00000000);//Reset BMTM1 Counter
		HT_CMP0->IER = 0x00000000; //Disable CMP Interrupt
		IO_FREE();//Turn off all switches
		CMP_ClearFlag(HT_CMP0, CMP_FLAG_RE);//Clear CMP0 interrupt flag
		focdataindex2.mCtrlp1.IPDpara.IPD_Time_CAP_Flag = 1; //Set Time Capture Flag
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles CMP1 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void CMP1_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles CMP2 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void CMP2_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles I2C interrupt.
 * @retval  None
 ************************************************************************************************************/
//void I2C0_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles SPI interrupt.
 * @retval  None
 ************************************************************************************************************/
//void SPI0_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles USART interrupt.
 * @retval  None
 ************************************************************************************************************/
//void USART0_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles UART interrupt.
 * @retval  None
 ************************************************************************************************************/
//void UART0_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles PDMA_CH0-1 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void PDMA_CH0_1_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles PDMA_CH2-3 interrupt.
 * @retval  None
 ************************************************************************************************************/
void PDMA_CH2_3_IRQHandler(void)
{
	if (PDMA_GetFlagStatus(PDMA_CH3, PDMA_FLAG_GE | PDMA_FLAG_TE))
  {
    /* Clear interrupt flags                                                                                */
    PDMA_ClearFlag(PDMA_CH3, PDMA_FLAG_GE | PDMA_FLAG_TE);
  }
}

/*********************************************************************************************************//**
 * @brief   This function handles PDMA_CH4-5 interrupt.
 * @retval  None
 ************************************************************************************************************/
void PDMA_CH4_5_IRQHandler(void)
{
	if (PDMA_GetFlagStatus(PDMA_CH5, PDMA_FLAG_GE | PDMA_FLAG_TE))
  {
    /* Clear interrupt flags                                                                                */
    PDMA_ClearFlag(PDMA_CH5, PDMA_FLAG_GE | PDMA_FLAG_TE);
		//isrpara1.ISRFlag.bits.PDMA_CH4_5_ISRF = 1;
	}
}

/*********************************************************************************************************//**
 * @brief   This function handles Single Channel Timer 0 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void SCTM0_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles Single Channel Timer 1 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void SCTM1_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles Single Channel Timer 2 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void SCTM2_IRQHandler(void)
//{
//}

/*********************************************************************************************************//**
 * @brief   This function handles Single Channel Timer 3 interrupt.
 * @retval  None
 ************************************************************************************************************/
//void SCTM3_IRQHandler(void)
//{
//}


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */


