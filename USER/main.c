/*********************************************************************************************************//**
 * @file    main.c
 * @version V1.00
 * @date    12/31/2019
 * @brief   Main program.
 *************************************************************************************************************
 *
 * <h2><center>Copyright (C) 2018 Holtek Semiconductor Inc. All rights reserved</center></h2>
 *
 ************************************************************************************************************/
 
/* Includes ------------------------------------------------------------------------------------------------*/
#include "main.h"

u32 IDtestbuf;

#pragma push
#pragma Ospace
#pragma O2
void Delay(u32 count)
{while(count--);}
#pragma pop
//20251016
volatile uint32_t pwm_timerA = 0;
volatile uint16_t PWM_TIMER_MAX=1000; // 根据需要调整 20251016
volatile uint32_t pwm_counterA = 0;
volatile uint32_t pwm_compare = 500; // 可以根据需要调整占空比


//20251016
void PWM_Software(void) {
    pwm_timerA++;
    if (pwm_timerA >= PWM_TIMER_MAX) {
        pwm_timerA = 0;
        pwm_counterA++;
        if (pwm_counterA >= pwm_compare) {
            GPIO_ClearOutBits(HT_GPIOC, GPIO_PIN_0);
            pwm_counterA = 0;
        } else {
            GPIO_SetOutBits(HT_GPIOC, GPIO_PIN_0);
        }
    }
}
/*********************************************************************************************************//**
  * @brief  Main program.
  * @retval None
  ***********************************************************************************************************/
int main(void)
{	
	HT32_Init(); 							//Init. HT32F65240 peripheral function.
	InitFOCPARA();						//Init. FOC parameters form UserPara.h setting by user.
	InitFOCLib();							//Init. FOC algorithm parameters.
	Init_ISR_FUN_PARA();			//Init. detection flags of ISR event. 
	IniMCTRLSTATE();					//Init. motor control state. 
	InitUserPara();						//Init. user define parameters. 
	Init_DebugPARA();					//Init. moitor & control parameters of BLDC workshop.
	pu.HwInit(&pu);						//Init. system protection related register.
	pu.ParInit(&pu);					//Init. system protection parameters. 
	
	//20251013	
//	SysTick_Config(60000);
//  NVIC_SetPriority (SysTick_IRQn,3); 
//  NVIC_EnableIRQ(SysTick_IRQn); 

	
#if (MOTOR_HVPB == 1)
	HT_GPIOB -> SRR = GPIO_PIN_15; 			//Relay On
#endif

#ifdef EVB_65240	
#if (CFAN_EVB_65240 == 1)
	//Power on beep
	BuzzerPara.BuzzerOnflag = 1;
#endif
#endif

	while (1)                           			/*Infinite loop*/
	{						
		if(isrpara1.ISRFlag.bits.BFTM0_ISRF){ 	/*1msec loop*/
			isrpara1.ISRFlag.bits.BFTM0_ISRF = 0;
			UserFunction();												//User define function 
			FOCDataWriteFUNC();										//Write data to FOC parameters form BLDC workshop
			FOCDataMonitor();											//Setting data type for transmitting data to BLDC workshop
			MotorControlStateMachine();						//Motor control state machine
			SystemErrorDetection();								//System error detection & do the protection mechanism; Error Items: OCP, OTP, UVP, OVP
		}																				/*1msec loop end*/
		PWM_Software();
		//Watch dog reload
		if(HT_CKCU->APBCCR1 & 0x00000010){
			WDT_Restart();
		}
	}																					/*Infinite loop end*/
}

#if (ENABLE_CKOUT == 1)
void CKOUTConfig(void);
#endif

/*********************************************************************************************************//**
  * @brief  Configure the debug output clock.
  * @retval None
  ***********************************************************************************************************/
#if (ENABLE_CKOUT == 1)
void CKOUTConfig(void)
{
  CKCU_CKOUTInitTypeDef CKOUTInit;

  AFIO_GPAConfig(AFIO_PIN_9, AFIO_MODE_15);
  CKOUTInit.CKOUTSRC = CKCU_CKOUTSRC_HCLKC_DIV16;
  CKCU_CKOUTConfig(&CKOUTInit);
}
#endif

/*********************************************************************************************************//**
  * @brief  Report both the error name of the source file and the source line number.
  * @param  filename: pointer to the source file name.
  * @param  uline: error line source number.
  * @retval None
  ***********************************************************************************************************/
#if (HT32_LIB_DEBUG == 1)
void assert_error(u8* filename, u32 uline)
{
  while (1)
  {
  }
}
#endif
