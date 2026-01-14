#ifndef _PROTECTUNIT_H_
#define _PROTECTUNIT_H_

#include "ht32f5xxxx_01.h"

#define def_ProtectUnitSampleFreq              1000  //Unit:Hz    
#define def_VoltageStartUpTime                 1     //Unit:sec 
#define def_VoltageStartUpTimeNumber          (u32)(def_ProtectUnitSampleFreq * def_VoltageStartUpTime)
#define def_ProtectUnit12BitAdcLpfBandWidth    50    //Unit:Hz(Range:0 ~ 0.5*def_ProtectUnitSampleFreq)           
#define def_ProtectUnit12BitAdcLpfGain_S16Q8  (s16)(def_ProtectUnit12BitAdcLpfBandWidth * 6.28 * 256 / def_ProtectUnitSampleFreq)
/*
* Protect Unit-Comperator Configuration Mapping Register def.
* CMPRx,CVRVALRx,CMPCIx (x = 0~2)
*/
// CMPCRx Register (x = 0~2)
typedef union{
	struct{
		u32 CMPEN:1;
		u32 CMPSM:1;
		u32 CMPHM:2;
		u32 CMPINSEL:2;
		u32 CMPPOL:1;
		u32 SYNCSEL:1;
		u32 CVREN:1;
		u32 CVROE:1;
		u32 RES:1;
		u32 CMPOSEL:3;
		u32 CMPWPEN:1;
		u32 CMPSTS:1;
		u32 PROTECT:16;
	}Bit;
	u32 all;
}CMPCRxBit;
typedef struct{
	volatile CMPCRxBit CMPCRxReg;
}CMPCRx_Reg;
// CVRVALRx Register (x = 0~2)
#ifdef EVB_65232
typedef union{
	struct{
		u32 CVRVAL:8;
		u32 RES:24;
	}Bit;
	u32      all;
}CVRVALRxBit;
#elif defined(EVB_65240)
typedef union{
	struct{
		u32 CVRVAL:6;
		u32 RES:26;
	}Bit;
	u32      all;
}CVRVALRxBit;
#else
#endif
typedef struct{
	volatile CVRVALRxBit CVRVALRxReg;
}CVRVALRx_Reg;
// CMPCIx  Register (x = 0~2)
typedef union{
	struct{
		u32 CMPIPSEL:2;
		u32 RES:30;
	}Bit;
	u32	all;
}CMPCIxBit;
typedef struct{
	volatile CMPCIxBit CMPCIxReg;
}CMPCIx_Reg;
// CMPTFRx Register
typedef union{
	struct{
		u32 CMPFF:1;
		u32 CMPRF:1;
		u32 RES:6;
		u32 CMPFDEN:1;
		u32 CMPRDEN:1;
		u32 RES1:22;
	}Bit;
	u32	all;
}CMPTFRxBit;
typedef struct{
	volatile CMPTFRxBit CMPTFRxReg;
}CMPTFRx_Reg;
/*
* Protect Unit-MCTM Break Module Configuration Mapping Register def.
* CH0OCFR,CH1OCFR,CH2OCFR,CHCTR,CHBRKCTR
*/
// CHxOCFR Register(x = 0~2)
typedef union{
	struct{
		u32 CHxOM0:1;
		u32 CHxOM1:1;
		u32 CHxOM2:1;
		u32 RES:1;
		u32 CHxPRE:1;
		u32 CHxIMAE:1;
		u32 RES1:2;
		u32 CHxOM3:1;
		u32 RES2:23;
	}Bit;
	u32    all;
}CHxOCFRBit;
typedef struct{
	volatile CHxOCFRBit CHxOCFRReg;
}CHxOCFR_Reg;
// CHCTR Register 
typedef union{
	struct{
		u32 CH0E:1;
		u32 CH0NE:1;
		u32 CH1E:1;
		u32 CH1NE:1;
		u32 CH2E:1;
		u32 CH2NE:1;
		u32 CH3E:1;
		u32 RES:25;
	}Bit;
	u32    all;
}CHCTRBit;
typedef struct{
	volatile CHCTRBit CHCTRReg;
}CHCTR_Reg;
//CHBRKCTR Register 
#ifdef EVB_65232
typedef union{
	struct{
		u32 BK0E:1;
		u32 BK0P:1;
		u32 BK1E:1;
		u32 BK1P:1;
		u32 CHMOE:1;
		u32 CHAOE:1;
		u32 BK0CMP0:1;
		u32 BK0CMP1:1;
		u32 BK0FN:2;
		u32 BK0FF:2;
		u32 BK1FN:2;
		u32 BK1FF:2;
		u32 LOCKLV:2;
		u32 GFSEL:1;
		u32 RES1:1;
		u32 CHOSSI:1;
		u32 CHOSSR:1;
		u32 BK1CMP0:1;
		u32 BK1CMP1:1;
		u32 CHDTG:8;
	}Bit;
	u32 all;
}CHBRKCTRBit;
#elif defined(EVB_65240)
typedef union{
	struct{
		u32 BK0E:1;
		u32 BK0P:1;
		u32 BK1E:1;
		u32 BK1P:1;
		u32 CHMOE:1;
		u32 CHAOE:1;
		u32 RES:2;
		u32 BK0FN:2;
		u32 BK0FF:2;
		u32 BK1FN:2;
		u32 BK1FF:2;
		u32 LOCKLV:2;
		u32 GFSEL:1;
		u32 RES1:1;
		u32 CHOSSI:1;
		u32 CHOSSR:1;
		u32 RES2:2;
		u32 CHDTG:8;
	}Bit;
	u32 all;
}CHBRKCTRBit;
#else
#endif
typedef struct{
	volatile CHBRKCTRBit CHBRKCTRReg;
}CHBRKCTR_Reg;
// CHBRKCFR Register
typedef union{
	struct{
		u32 CH0OIS:1;
		u32 CH0OISN:1;
		u32 CH1OIS:1;
		u32 CH1OISN:1;
		u32 CH2OIS:1;
		u32 CH2OISN:1;
		u32 CH3OIS:1;
		u32 RES:25;
	}Bit;
	u32 all;
}CHBRKCFRBit;
typedef struct{
	volatile CHBRKCFRBit CHBRKCFRReg;
}CHBRKCFR_Reg;
/* Protect Unit H.W Interface struct
*  HW Module: Comparator , MCTM Break unit
*  ptr_:pointer
*/
#ifdef EVB_65240
typedef struct{
	volatile CMPCRx_Reg *ptr_CMPCR[3];
	volatile CVRVALRx_Reg *ptr_CVRVALR[3];
	volatile CMPCIx_Reg  *ptr_CMPCI[3];
	volatile CMPTFRx_Reg *ptr_CMPTFR[3];
}PUHW_CMP;
#define PUHW_CMP_DEFAULTS {\
	{(CMPCRx_Reg *)&(HT_CMP0->CR),(CMPCRx_Reg *)&(HT_CMP1->CR),(CMPCRx_Reg *)&(HT_CMP2->CR)},\
	{(CVRVALRx_Reg *)&(HT_CMP0->VALR),(CVRVALRx_Reg *)&(HT_CMP1->VALR),(CVRVALRx_Reg *)&(HT_CMP2->VALR)},\
	{(CMPCIx_Reg *)&(HT_CMP0->ICR),(CMPCIx_Reg *)&(HT_CMP1->ICR),(CMPCIx_Reg *)&(HT_CMP2->ICR)} ,\
	{(CMPTFRx_Reg *)&(HT_CMP0->TFR),(CMPTFRx_Reg *)&(HT_CMP1->TFR),(CMPTFRx_Reg *)&(HT_CMP2->TFR)},\
}
#elif defined(EVB_65232)
typedef struct{
	volatile CMPCRx_Reg *ptr_CMPCR[2];
	volatile CVRVALRx_Reg *ptr_CVRVALR[2];
	volatile CMPCIx_Reg  *ptr_CMPCI[2];
	volatile CMPTFRx_Reg *ptr_CMPTFR[2];
}PUHW_CMP;
#define PUHW_CMP_DEFAULTS {\
	{(CMPCRx_Reg *)&(HT_CMP0->CR),(CMPCRx_Reg *)&(HT_CMP1->CR)},\
	{(CVRVALRx_Reg *)&(HT_CMP0->VALR),(CVRVALRx_Reg *)&(HT_CMP1->VALR)},\
	{(CMPCIx_Reg *)&(HT_CMP0->ICR),(CMPCIx_Reg *)&(HT_CMP1->ICR)} ,\
	{(CMPTFRx_Reg *)&(HT_CMP0->TFR),(CMPTFRx_Reg *)&(HT_CMP1->TFR)},\
}
#else
#endif
typedef struct{
	volatile CHxOCFR_Reg *ptr_CHOCFR[3];
	volatile CHCTR_Reg *ptr_CHCTR;
	volatile CHBRKCTR_Reg *ptr_CHBRKCTR;
	volatile CHBRKCFR_Reg *ptr_CHBRKCFR;
}PUHW_MCTMBRAKE;
#define PUHW_MCTMBRAKE_DEFAULTS {\
	{(CHxOCFR_Reg *)&(HT_MCTM0->CH0OCFR),(CHxOCFR_Reg *)&(HT_MCTM0->CH1OCFR),(CHxOCFR_Reg *)&(HT_MCTM0->CH2OCFR)},\
	(CHCTR_Reg *) &(HT_MCTM0->CHCTR),\
	(CHBRKCTR_Reg *)&(HT_MCTM0->CHBRKCTR),\
	(CHBRKCFR_Reg *)&(HT_MCTM0->CHBRKCFR),\
}
/*12-bit Adc Lowpass Filter Object
* i_:Module Input
* o_:Module Output
* v_:Module Operation vaiable
*/
typedef struct lpf12bitadc{
	u16 i_In;
	s16 o_Out;
	s16 v_IncOut;
	s16 v_IncIn;
	s16 par_Gain;
	void(*Init)(struct lpf12bitadc*);
	void(*Do)(struct lpf12bitadc*);
}LPF12BitAdc;
#define LPF12BitAdc_DEFAULTS { \
	0,\
	0,\
	0,\
	0,\
	0,\
	InitLpf12BitAdc,\
	DoLpf12BitAdc,\
}
extern void InitLpf12BitAdc(LPF12BitAdc *);
extern void DoLpf12BitAdc(LPF12BitAdc *);
/* 
*  The Main Protect Unit Object Structure
*/
typedef union
{
	struct
	{
		u8 UnderSpeedErrorFlag : 1;
		u8 HallCodeErrorFlag: 1;
		u8 BlockErrorFlag: 1;
		u8 OverVoltageErrorFlag: 1;
		u8 UnderVoltageErrorFlag: 1;
		u8 OverCurrentErrorFlag: 1;
		u8 LackPhaseErrorFlag: 1;
		u8 OverSpeedErrorFlag : 1;
	}Bits;
	unsigned char all;
}MOTOR_ERRFLAG;
typedef union
{
	struct
	{
		unsigned char OverTempErrorFlag : 1;
		unsigned char Reverse : 7;
	}Bits;
	unsigned char all;
}MOTOR_ERRFLA2;
typedef union
{
	struct
	{
		unsigned char SpeedErrorEN : 1;
		unsigned char HallCodeErrorEN : 1;
		unsigned char BlockErrorEN: 1;
		unsigned char OverVoltageErrorEN : 1;
		unsigned char UnderVoltageErrorEN:1;
		unsigned char OverCurrentErrorEN:1;
		unsigned char LackPhaseErrorEN:1;
		unsigned char OverTempErrorEN: 1;	
	}Bits;
	unsigned char all;
}PROTECT_FUNCTIONFLGA;
typedef struct pu{
  PUHW_CMP				Hw_CMP;
  PUHW_MCTMBRAKE	Hw_MCTM;
	LPF12BitAdc     Vdc12BitAdcLpf; 
	LPF12BitAdc     OTP12BitAdcLpf;
	u32             v_VoltageSetUpCounter;
	void(*HwInit)(struct pu*);
	void(*ParInit)(struct pu*);
	void(*Do)(struct pu*);
	void(*PwmFree)(struct pu*);
	void(*PwmBrake)(struct pu*);
	void(*PwmReturn)(struct pu*);
	void(*PuErrFlagClear)(struct pu*);
	MOTOR_ERRFLAG 				ErrFlag;
	MOTOR_ERRFLA2         ErrFlag2;
	PROTECT_FUNCTIONFLGA	PuEnFlag;
}PROTECTUNIT;
#define PROTECTUNIT_DEFAULTS {\
	PUHW_CMP_DEFAULTS,\
	PUHW_MCTMBRAKE_DEFAULTS,\
	LPF12BitAdc_DEFAULTS,\
	LPF12BitAdc_DEFAULTS,\
	0,\
	ProtectUnitHwInit,\
	ProtectUnitParInit,\
	ProtectUnitProcess,\
	PwmFreeRun,\
	PwmDynamicBrake,\
	PwmReturnNormal,\
	PwmFlagClear,\
	0,\
	0,\
	0,\
}
//Protect Unit Main Process.
extern void ProtectUnitHwInit(PROTECTUNIT *);
extern void ProtectUnitParInit(PROTECTUNIT *);
extern void ProtectUnitProcess(PROTECTUNIT *);
extern void PwmFreeRun(PROTECTUNIT *);
extern void PwmDynamicBrake(PROTECTUNIT *);
extern void PwmReturnNormal(PROTECTUNIT *);
extern void PwmFlagClear(PROTECTUNIT *);
//Protect Unit Sub Process.
extern void OverVoltageProtect(PROTECTUNIT *);
extern void UnderVoltageProtect(PROTECTUNIT *);
extern void OCPErroFlagSetting(PROTECTUNIT *);
extern void OverTemperatureProtect(PROTECTUNIT *);
// ProtectUnit Object declare.
extern PROTECTUNIT pu;

extern void IO_FREE(void);

#endif
