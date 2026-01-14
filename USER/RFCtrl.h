#ifndef _RFCTRL_H_
#define _RFCTRL_H_

#include "ht32f5xxxx_01.h"
#include "foc_lib.h"
#include "ht32f65240_it.h"
#include "Debug.h"
#include "UserPara.h"

//RF Control
#define START_RX_CMD 0x01
#define RF_GET_STATUS_CMD 0x81
#define RF_GET_DATA_CMD 0x82
#define RF_RX_DATA 0x20

#define BUZZER_ON_TIME_MSEC 100

typedef struct{
	u16 BuzzerOnCnt;
	u16 BuzzerOnLimit;
	u8 BuzzerOnflag;
}BUZZER_PARA;

typedef enum{
	RFIdle = 0, 
	ENABLEUART = 1,
	GET_RF_STATUS = 2,
	GET_RF_Data = 3,
	RF_DATA_DEBOUNCE = 4,
	STARTRX = 5
}RF_STATE;

typedef struct{
	RF_STATE rfstate;
	u8 rf_data_buf;
	u8 rf_data_last;
	u16 delay_cnt;
	u8 same_data_cnt;
	u8 fan_sec;
	u8 fan_dir;
	u8 cw_ccw_flag;
	u16 cw_ccw_cnt;
}RF_PARA;

extern void RF_FUNC(void);
extern void InitBuzzerFunction(void);
extern void InitRFControl(void);

extern BUZZER_PARA BuzzerPara;

#endif
