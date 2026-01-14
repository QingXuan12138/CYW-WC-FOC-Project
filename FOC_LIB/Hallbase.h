#ifndef _HALL_BASE_H_
#define _HALL_BASE_H_

#include "ht32f5xxxx_01.h"
#include "Parameter.h"

typedef enum {
	Unknow = 0,
	Forward = 1,				
	Reverse = 2					
} ROTATE_DIR;

typedef struct {
	ROTATE_DIR LastRotateDirection;
	ROTATE_DIR CurRotateDirection;		// Current Rotate Direction
	ROTATE_DIR CmdRotateDirection;		// Rotate Direction Command

	u8 Hall_Code;
	u8 Sector;
	u8 LastSector[2];
	
	u8 uc_flag;

	u32 transPeriod;		// The hall signal transition period

	s16 Spd_fbk;
	s16 Spd_freq;

	u16 H_EstTheta;			// Estimated rotor angle
	u16 theta_incr;			// Rotor angle incremental

	u16 Real_theta;			// The real rotor angle
	s16 theta_err;			// the error between real angle and estimated angel

	u8 HallSector_Table[8];

	u16 S1_DEG;
	u16 S2_DEG;
	u16 S3_DEG;
	u16 S4_DEG;
	u16 S5_DEG;
	u16 S6_DEG;

	s16 K_comp;
	s16 SpdLim;
	s16 wma;
	s16 ThetaK;
	u32 Spd_K;
	u32 Spd_K_1;
	u32 Spd_K_2;
	u32 Spd_K_3;
	u32 Spd_K_4;
	u32 Spd_K_5;
	u32 Spd_K_6;
	
	u8 HallChangeCnt;
	u32 transPeriod_temp;
	u8 TimerCap_cnt;
	u8 HallErrFlag;
	u8 HallErrDetEnFlag;
	
	s16 DIR_CHG_Theta_Offset;
	s16 startup_lead_theta;
	u16 timer_cnt_buf[5];
}HALL_PARA;

typedef union{
	HALL_PARA hpara1;
	unsigned char DataMapArray[sizeof(HALL_PARA)];
}FOC_DATA_INDEX16;

extern FOC_DATA_INDEX16 focdataindex16;

extern u16 GetTimerCnt(void);
extern u8 Capture_HallValue(void);
extern void HallCodeChangedEvent(void);
extern void TimerOverflowEvent(void);
	
//Lib. Function
extern unsigned char GetSector(HALL_PARA *);
extern void MotorDirectionDetect(HALL_PARA *);
extern void GetRealRotorAngle(HALL_PARA *);
extern void HallSensorBased_PosEstimation(HALL_PARA *);

#endif
