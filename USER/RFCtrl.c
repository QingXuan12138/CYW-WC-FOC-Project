#include "RFCtrl.h"

BUZZER_PARA BuzzerPara;
RF_PARA rfpara;
#if (CFAN_EVB_65240 == 1)
void InitBuzzerFunction(void){
	BuzzerPara.BuzzerOnCnt = 0;
	BuzzerPara.BuzzerOnLimit = BUZZER_ON_TIME_MSEC;
	BuzzerPara.BuzzerOnflag = 0;
}

void InitRFControl(void){
	rfpara.rfstate = RFIdle;
	rfpara.rf_data_buf = 0x00;
	rfpara.rf_data_last = 0x00;
	rfpara.delay_cnt = 0;
	rfpara.same_data_cnt = 0;
	rfpara.fan_sec = 0;
	rfpara.fan_dir = 0;
	rfpara.cw_ccw_flag = 0;
	rfpara.cw_ccw_cnt = 0;
}

void fan_sec_spd(unsigned char fan_sec_temp)
{
	if(fan_sec_temp == 0){
		focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.0);
	}
	else if(fan_sec_temp == 1){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.19); //19% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.19);
	}
	else if(fan_sec_temp == 2){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.24); //24% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.24);
	}
	else if(fan_sec_temp == 3){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.29); //29% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.29);
	}
	else if(fan_sec_temp == 4){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.34); //34% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.34);
	}
	else if(fan_sec_temp == 5){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.36); //36% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.36);
	}	
	else if(fan_sec_temp == 6){
		if(rfpara.fan_dir == 0)
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(0.41); //41% Motor_Rated_Speed
		else
			focdataindex2.mCtrlp1.Spd_CMD = _IQ(-0.41);
	}	
}

void OPERATE_RF_DATA(void){
	if(rfpara.rf_data_buf == 0xA9){ //Spd1
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(1);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xAD){ //Spd2
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(2);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xA1){	//Spd3
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(3);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xA2){	//Spd4
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(4);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xA5){	//Spd5
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(5);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xAA){	//Spd6
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0)
			focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 1;		
		fan_sec_spd(6);
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xAE){	//Motor Stop
		focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = 0;
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
	else if(rfpara.rf_data_buf == 0xA6){	//Motor CW & CCW
		focdataindex2.mCtrlp1.Spd_CMD = -focdataindex2.mCtrlp1.Spd_CMD;
		if(focdataindex2.mCtrlp1.Spd_CMD>0)
			rfpara.fan_dir = 0;
		else
			rfpara.fan_dir = 1;
		BuzzerPara.BuzzerOnflag = 1;
		rfpara.rf_data_last = rfpara.rf_data_buf;
	}
}

void RF_FUNC(void){
		//RF Control
	if(rfpara.cw_ccw_flag){
		rfpara.cw_ccw_cnt++;
		if(rfpara.cw_ccw_cnt > 1000){
			rfpara.cw_ccw_cnt = 0;
			rfpara.cw_ccw_flag = 0;
		}
	}
	
	switch(rfpara.rfstate)
	{
		case RFIdle:
			if(isrpara1.ISRFlag.bits.EXTI9_ISRF == 1){				
				isrpara1.ISRFlag.bits.EXTI9_ISRF = 0;
				rfpara.rfstate = ENABLEUART;
			}			
			else if(GPIO_ReadInBit(HT_GPIOB,GPIO_PIN_9) == 0){
				rfpara.rfstate = ENABLEUART;
			}
			break;
		case ENABLEUART:
			if(++rfpara.delay_cnt>10){
				rfpara.delay_cnt = 0;
				USART_PDMACmd(HT_UART0, USART_PDMAREQ_TX, ENABLE);
				USART_PDMACmd(HT_UART0, USART_PDMAREQ_RX, ENABLE);
				USART_TxCmd(HT_UART0, ENABLE);
				USART_RxCmd(HT_UART0, ENABLE);
				RFCMDWriteFUNC(RF_GET_STATUS_CMD);
				rfpara.rfstate = GET_RF_STATUS;
			}			
			break;
		case GET_RF_STATUS:
			if(++rfpara.delay_cnt>2){
				rfpara.delay_cnt = 0;
				if(RFDataReadFUNC() & RF_RX_DATA){
					RFCMDWriteFUNC(RF_GET_DATA_CMD);
					rfpara.rfstate = GET_RF_Data;
				}
				else{
					USART_PDMACmd(HT_UART0, USART_PDMAREQ_TX, DISABLE);
					USART_PDMACmd(HT_UART0, USART_PDMAREQ_RX, DISABLE);
					USART_TxCmd(HT_UART0, DISABLE);
					USART_RxCmd(HT_UART0, DISABLE);
					rfpara.rfstate = RFIdle;
				}
			}
			break;
		case GET_RF_Data:
			if(++rfpara.delay_cnt>2){
				rfpara.delay_cnt = 0;
				rfpara.rf_data_buf = RFDataReadFUNC();
				rfpara.rfstate = RF_DATA_DEBOUNCE;
			}
			break;
		case RF_DATA_DEBOUNCE:
			if(rfpara.rf_data_buf != rfpara.rf_data_last){
				OPERATE_RF_DATA();
				if(rfpara.rf_data_buf == 0xA6){
					rfpara.cw_ccw_flag = 1;
				}
			}
			else{
				if(rfpara.rf_data_buf == 0xA6){
					if(rfpara.cw_ccw_flag){
						rfpara.cw_ccw_cnt = 0;
					}
					else{
						rfpara.cw_ccw_flag = 1;
						BuzzerPara.BuzzerOnflag = 1;
						OPERATE_RF_DATA();
						rfpara.rf_data_last = rfpara.rf_data_buf;
					}
				}
			}
			rfpara.rfstate = STARTRX;
			
			//
			RFCMDWriteFUNC(START_RX_CMD);
			break;
		case STARTRX:
			if(++rfpara.delay_cnt > 5){
				rfpara.delay_cnt = 0;
				USART_PDMACmd(HT_UART0, USART_PDMAREQ_TX, DISABLE);
				USART_PDMACmd(HT_UART0, USART_PDMAREQ_RX, DISABLE);
				USART_TxCmd(HT_UART0, DISABLE);
				USART_RxCmd(HT_UART0, DISABLE);
				rfpara.rfstate = RFIdle;
			}
			break;
	}
	
	//Buzzer
	if(BuzzerPara.BuzzerOnflag == 1){
		HT_GPIOA -> SRR = GPIO_PIN_5; 
		if(++BuzzerPara.BuzzerOnCnt > BuzzerPara.BuzzerOnLimit){
			BuzzerPara.BuzzerOnCnt = 0;
			BuzzerPara.BuzzerOnflag = 0;
			HT_GPIOA -> RR = GPIO_PIN_5;  
		}
	}
}
#endif
