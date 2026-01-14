#include "User.h"

//20250925
#include "vofa.h" 
#include <string.h>


////   20251104
#define POTENTIOMETER_MIN_RAW   0
#define POTENTIOMETER_MAX_RAW   3700
#define MOTOR_SPEED_MIN_RPM     0
#define MOTOR_SPEED_MAX_RPM     45000
#define POT_RAW_RANGE           (POTENTIOMETER_MAX_RAW - POTENTIOMETER_MIN_RAW) 
#define MOTOR_SPEED_RANGE_RPM   (MOTOR_SPEED_MAX_RPM - MOTOR_SPEED_MIN_RPM)    

volatile float g_target_speed_rpm = 0.0f; 
volatile float g_target_speed_rpm2 = 0.0f; 
volatile u8 g_target_speed_rpm_flag = 0; 
volatile u8 g_target_speed_rpm_flag2 = 0; 
u16 Max_g_target_speed_rpm=0;
u16 add=0;

const uint8_t JUSTFLOAT_TAIL[4] = {0x00, 0x00, 0x80, 0x7f};

////20250923
uint8_t USART_TxBuffer[10];
//#define USART_SR_TC (1 << 6) // TC标志位

//20251016
volatile uint32_t pwm_timer = 0;


ADC_MOVAVG_PARA VRadcmova;
ADC_MOVAVG_PARA DCBUSmova;


void Init_ADC_MOVAVG_PARA(void)
{
	u8 i;
	VRadcmova.ADC_NEW_VAL = 0;
	VRadcmova.ADC_ARRAY_CNT = 0;
	VRadcmova.ADC_MOVA_VAL = 0;
	VRadcmova.ADC_SUM = 0;
	for(i=0;i<=7;i++)
		VRadcmova.ADC_VAL[i] = 0;
}
u16 MOVAVG_ADCVal_Read(ADC_MOVAVG_PARA *adc_mov_avg_para)
{
	if(adc_mov_avg_para->ADC_ARRAY_CNT<8){
	adc_mov_avg_para->ADC_SUM -= adc_mov_avg_para->ADC_VAL[adc_mov_avg_para->ADC_ARRAY_CNT];
	adc_mov_avg_para->ADC_VAL[adc_mov_avg_para->ADC_ARRAY_CNT] = (u16)adc_mov_avg_para->ADC_NEW_VAL;
	adc_mov_avg_para->ADC_SUM = adc_mov_avg_para->ADC_SUM + adc_mov_avg_para->ADC_VAL[adc_mov_avg_para->ADC_ARRAY_CNT];
	adc_mov_avg_para->ADC_MOVA_VAL = (u16)(adc_mov_avg_para->ADC_SUM>>3);
	adc_mov_avg_para->ADC_ARRAY_CNT++;
	if(adc_mov_avg_para->ADC_ARRAY_CNT == 8)
		adc_mov_avg_para->ADC_ARRAY_CNT = 0;
	}
	else{
		adc_mov_avg_para->ADC_ARRAY_CNT = 0;
	}
	
	return adc_mov_avg_para->ADC_MOVA_VAL;
}

void InitUserPara(void){
	Init_ADC_MOVAVG_PARA();
#if (CFAN_EVB_65240 == 1)	
	InitBuzzerFunction();
	InitRFControl();
#endif
}

////20250925
void USART_SendFloat(HT_USART_TypeDef* USARTx, float data) {
	
    uint8_t dataBytes[4]; 
    uint8_t i;
    memcpy(dataBytes, &data, sizeof(float));
    for (i = 0; i < 4; i++) {
        USART_SendData(USARTx, dataBytes[i]);
        while (USART_GetFlagStatus(USARTx, USART_FLAG_TXDE) == RESET); 
    }

    for ( i = 0; i < 4; i++) {
        USART_SendData(USARTx, JUSTFLOAT_TAIL[i]);
        while (USART_GetFlagStatus(USARTx, USART_FLAG_TXDE) == RESET); 
    }
}

//20251104
float MapPotentiometerToSpeed(uint32_t pot_raw_value) {
	
	  float normalized_value;
		float target_speed;
	

    if (pot_raw_value < POTENTIOMETER_MIN_RAW) {
        return (float)MOTOR_SPEED_MIN_RPM;
    }
    if (pot_raw_value > POTENTIOMETER_MAX_RAW) {
        return (float)MOTOR_SPEED_MAX_RPM;
    }
    normalized_value = (float)(pot_raw_value - POTENTIOMETER_MIN_RAW) / (float)POT_RAW_RANGE;
    target_speed = normalized_value * (float)MOTOR_SPEED_RANGE_RPM;

    return target_speed;
}


//运行时基	1ms
u8	jsq;
float  sp_spk;
void UserFunction(void)   //20250922
{	

//20251104
	
#if 1
	VRadcmova.ADC_NEW_VAL  = (u16)HT_ADC1->HDR[2];

//20251104

sp_spk=(focdataindex2.mCtrlp1.Spd_Fbk/32767.0f)*55000;
if(sp_spk<0)
{
  sp_spk=0;
}
	if(MOVAVG_ADCVal_Read(&VRadcmova)< 500){
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 0;
	}
	else if(MOVAVG_ADCVal_Read(&VRadcmova) > 500){
		focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;	
		
		g_target_speed_rpm = MapPotentiometerToSpeed(VRadcmova.ADC_NEW_VAL);
		
		    if(g_target_speed_rpm_flag2==0)
				{	
				  g_target_speed_rpm2=g_target_speed_rpm;
				}
 
			
				if(sp_spk>MOTOR_SPEED_MAX_RPM && Max_g_target_speed_rpm==0)
				{	
					add++;
							if(add>50)
							{
								add=0;
								g_target_speed_rpm_flag2=1;
								g_target_speed_rpm2-=50;
							}
				}				    
					  if(g_target_speed_rpm_flag2==1 && sp_spk<MOTOR_SPEED_MAX_RPM)
						{
							add++;
							if(add>30)
							{
								add=0;
								g_target_speed_rpm_flag2=2;
								Max_g_target_speed_rpm=g_target_speed_rpm2;
							}
						}  

				
				if(Max_g_target_speed_rpm>0)
				{	
					if(Max_g_target_speed_rpm<g_target_speed_rpm)
					{
					   g_target_speed_rpm2=Max_g_target_speed_rpm;
					}else
					{
						g_target_speed_rpm2=g_target_speed_rpm;
					}
				}			
	
		focdataindex2.mCtrlp1.Spd_CMD=g_target_speed_rpm2/1.593f;

	}
    USART_SendFloat(HT_UART0,sp_spk);
	
#endif
#if (CFAN_EVB_65240 == 1)
	RF_FUNC();
#endif
}


