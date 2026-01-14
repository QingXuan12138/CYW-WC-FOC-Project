#include "foc_lib.h"

FOC_DATA_INDEX2 focdataindex2;
FOC_DATA_INDEX3 focdataindex3;
FOC_DATA_INDEX4 focdataindex4;
FOC_DATA_INDEX5 focdataindex5;
FOC_DATA_INDEX6 focdataindex6;
FOC_DATA_INDEX7 focdataindex7;
FOC_DATA_INDEX8 focdataindex8;
FOC_DATA_INDEX9 focdataindex9;
FOC_DATA_INDEX10 focdataindex10;
FOC_DATA_INDEX11 focdataindex11;
FOC_DATA_INDEX12 focdataindex12;
FOC_DATA_INDEX13 focdataindex13;
FOC_DATA_INDEX14 focdataindex14;
FOC_DATA_INDEX15 focdataindex15;
FOC_DATA_INDEX16 focdataindex16;
FOC_DATA_INDEX18 focdataindex18;
FOC_DATA_INDEX19 focdataindex19;
FOC_DATA_INDEX20 focdataindex20;
FOC_DATA_INDEX21 focdataindex21;
FOC_DATA_INDEX22 focdataindex22;

/*******AT-CB(Degree30)******/
void AT_CB(void){
#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->SRR = 0x0200; //PC9, Set
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->RR = 0x0002; //PB1, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->SRR = 0x0100; //PC8, Set
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->SRR = 0x0001; //PB0, Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif
}
/*******************/


/*******BT-CB(Degree90)******/
void BT_CB(void){
#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->SRR = 0x0002; //PB1, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->SRR = 0x0100; //PC8, Set
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->SRR = 0x0001; //PB0, Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif
}
/*******************/


/*******BT-AB(Degree150)******/
void BT_AB(void){
#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->SRR = 0x0002; //PB1, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->RR = 0x0100; //PC8, Clear
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->SRR = 0x0001; //PB0, Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0002; //PB1 Set
	HT_GPIOB->RR = 0x0008; //PB3 Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0002; //PB1 Clear
	HT_GPIOB->SRR = 0x0008; //PB3 Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif	
}
/*******************/

/*******CT-AB(Degree210)******/
void CT_AB(void){
#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->RR = 0x0002; //PB1, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->RR = 0x0100; //PC8, Clear
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->SRR = 0x0001; //PB0, Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif	
}

/*******CT-BB(Degree270)******/
void CT_BB(void){
	#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->RR = 0x0002; //PB1, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->SRR = 0x0100; //PC8, Set
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->RR = 0x0001; //PB0, Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0 Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0 Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif
}	

/*******AT-BB(Degree330)******/
void AT_BB(void){
	#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->SRR = 0x0200; //PC9, Set
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->RR = 0x0002; //PB1, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Sied
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->SRR = 0x0100; //PC8, Set
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->RR = 0x0001; //PB0, Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0	
#else
	//PA14(PWM_CB),PA15(PWM_CT),Out
	//PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),Out
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0008; //PB3, Set
	HT_GPIOB->RR = 0x0002; //PB1,Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0,Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x0008; //PB3, Set
	HT_GPIOB->RR = 0x0002; //PB1,Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0,Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0008; //PB3, Clear
	HT_GPIOB->SRR = 0x0002; //PB1,Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0001; //PB0,Set
	HT_GPIOB->RR = 0x0004; //PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x0008; //PB3, Clear
	HT_GPIOB->SRR = 0x0002; //PB1,Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0001; //PB0,Clear
	HT_GPIOB->SRR = 0x0004; //PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif
}

void FOC_Delay(u32 count)
{while(count--);}

/*******************************************
Current Sampling for 2 shunt resistor
*******************************************/
__forceinline void cur_smp_2shunt(CURSAMP_PARA *cursampp,CLARK_PARA *clark_para){
	clark_para->Ia = (cursampp->IABUF - cursampp->IAOffset) * cursampp->I_SAMPK;
	clark_para->Ib = (cursampp->IBBUF - cursampp->IBOffset) * cursampp->I_SAMPK;
	clark_para->Ic = -(clark_para->Ia + clark_para->Ib);
}

/*******************************************
Clarke Transformation
* ABC to Alpha-Beta Transformation
* IX=IA
* IY=(IA+2IB)/SQRT(3)
*******************************************/
__forceinline void Clark(CLARK_PARA *clark_para)
{
 clark_para -> Ialpha = clark_para -> Ia;
 clark_para -> Ibeta = (((s32)(clark_para ->Ia) * (s32)(_IQ(INV_SQRT3)))>>QFORMAT) \
	+ (((s32)(clark_para ->Ib) * (s32)(_IQ(INV_SQRT3_DIV2)))>>QFORMAT);
}

/*******************************************
Park Transformation
* Alpha to Alpha-Beta Transformation
* ID=COS*IX+SIN*IY
* IQ=-SIN*IX+COS*IY
*******************************************/
__forceinline void Park(PARK_PARA *park_para)
{
	park_para -> Id = (s16)(((s32)(park_para -> cos) * (s32)(park_para -> Ialpha)) >>QFORMAT) \
	+ (s16)(((s32)(park_para -> sin) * (s32)(park_para -> Ibeta)) >>QFORMAT);
	park_para -> Iq = -(s16)(((s32)(park_para -> sin) * (s32)(park_para -> Ialpha)) >>QFORMAT) \
	+ (s16)(((s32)(park_para -> cos) * (s32)(park_para -> Ibeta)) >>QFORMAT);
}

/*******************************************
	Inverse Park Transformation
	* dq to Alpha-Beta Transformation
	* VX=COS*VD-SIN*VQ
	* VY=SIN*VD+COS*VQ
	*******************************************/
__forceinline void Inv_Park(INVPARK_PARA *invpark_para)
{
	invpark_para -> Valpha = (s16)(((s32)(invpark_para -> cos) * (s32)(invpark_para ->Vd)) >>QFORMAT) \
	- (s16)(((s32)(invpark_para ->sin) * (s32)(invpark_para ->Vq)) >>QFORMAT);
	invpark_para -> Vbeta = (s16)(((s32)(invpark_para ->sin) * (s32)(invpark_para ->Vd)) >>QFORMAT) \
	+ (s16)(((s32)(invpark_para ->cos) * (s32)( invpark_para ->Vq)) >>QFORMAT);
}

/*******************************************
Electrical Theta Compensation
*******************************************/
void ThetaCompFunc(THETA_COMP_PARA *thetacomppara){
	if(thetacomppara->RealSpd < thetacomppara->SpdSec4){
		if(thetacomppara->RealSpd > thetacomppara->SpdSec3){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp3Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec3) * (s32)(thetacomppara->K_ThetaCOMP4)) >> QFORMAT);
		}
		else if(thetacomppara->RealSpd > thetacomppara->SpdSec2){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp2Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec2) * (s32)(thetacomppara->K_ThetaCOMP3)) >> QFORMAT);
		}
		else if(thetacomppara->RealSpd > thetacomppara->SpdSec1){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp1Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec1) * (s32)(thetacomppara->K_ThetaCOMP2)) >> QFORMAT);
		}
		else{
			thetacomppara->ThetaComp = (u16)(((s32)(thetacomppara->RealSpd) * (s32)(thetacomppara->K_ThetaCOMP1)) >> QFORMAT);
		}
	}
	else{
		if(thetacomppara->RealSpd < thetacomppara->SpdSec5){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp4Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec4) * (s32)(thetacomppara->K_ThetaCOMP5)) >> QFORMAT);
		}
		else if(thetacomppara->RealSpd < thetacomppara->SpdSec6){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp5Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec5) * (s32)(thetacomppara->K_ThetaCOMP6)) >> QFORMAT);
		}
		else if(thetacomppara->RealSpd < thetacomppara->SpdSec7){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp6Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec6) * (s32)(thetacomppara->K_ThetaCOMP7)) >> QFORMAT);
		}
		else if(thetacomppara->RealSpd < thetacomppara->SpdSec8){
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp7Max \
			+ (u16)(((s32)(thetacomppara->RealSpd - thetacomppara->SpdSec7) * (s32)(thetacomppara->K_ThetaCOMP8)) >> QFORMAT);
		}
		else{
			thetacomppara->ThetaComp = thetacomppara-> ThetaComp8Max;
		}	
	}
}

/*******************************************
PI Controller
*******************************************/
__forceinline void PI_FUNC1(PID_PARA *pidpara)
{
	s32 wIntegral_Term,houtput_32;
  s64 dwAux; 
 
  // error computation
  pidpara->Err = pidpara->Ref - pidpara->Fdb;
 
  // Proportional term computation
#if (PID_REZ == PID_REZ_Q13)
  pidpara->Up = (((s32)(pidpara->Kp) * (s32)(pidpara->Err)) >> HS_QFORMAT);
#else
	pidpara->Up = (((s64)(pidpara->Kp) * (s64)(pidpara->Err)) >> QFORMAT);
#endif

  // Integral term computation
  if (pidpara->Ki == 0)
  {
    pidpara->Ui = 0;
  }
  else
  { 
#if (PID_REZ == PID_REZ_Q13)
    wIntegral_Term = (((s32)(pidpara->Ki) * (s32)(pidpara->Err)) >> HS_QFORMAT);
#else
		wIntegral_Term = (((s64)(pidpara->Ki) * (s64)(pidpara->Err)) >> QFORMAT);
#endif
    dwAux = pidpara->Ui + wIntegral_Term;
    
    if (dwAux > pidpara->Integral_OutMax){
      pidpara->Ui = pidpara->Integral_OutMax;
    }
    else if (dwAux < pidpara->Integral_OutMin){ 
			pidpara->Ui = pidpara->Integral_OutMin;
		}
		else{
		 pidpara->Ui = (s32)(dwAux);
		}
  }

	houtput_32 = (pidpara->Up + pidpara->Ui);
  
	if (houtput_32 >= pidpara->OutMax){
			pidpara->Out = (pidpara->OutMax);		  			 	
	}
	else if (houtput_32 < pidpara->OutMin){
			pidpara->Out = (pidpara->OutMin);
	}
	else{
			pidpara->Out = (houtput_32);
	}
}
/*******************************************
PID Controller
*******************************************/
__forceinline void PID_FUNC1(PID_PARA *pidpara)
{
	s32 wIntegral_Term,houtput_32;
  s64 dwAux; 
 
  // error computation
  pidpara->Err = pidpara->Ref - pidpara->Fdb;
 
  // Proportional term computation
#if (PID_REZ == PID_REZ_Q13)
  pidpara->Up = (((s32)(pidpara->Kp) * (s32)(pidpara->Err)) >> HS_QFORMAT);
#else
	pidpara->Up = (((s64)(pidpara->Kp) * (s64)(pidpara->Err)) >> QFORMAT);
#endif

  // Integral term computation
  if (pidpara->Ki == 0)
  {
    pidpara->Ui = 0;
  }
  else
  {
#if (PID_REZ == PID_REZ_Q13)	
    wIntegral_Term = (((s32)(pidpara->Ki) * (s32)(pidpara->Err)) >> HS_QFORMAT);
#else
		wIntegral_Term = (((s64)(pidpara->Ki) * (s64)(pidpara->Err)) >> QFORMAT);
#endif
    dwAux = pidpara->Ui + wIntegral_Term;
    
    if (dwAux > pidpara->Integral_OutMax){
      pidpara->Ui = pidpara->Integral_OutMax;
    }
    else if (dwAux < pidpara->Integral_OutMin){ 
			pidpara->Ui = pidpara->Integral_OutMin;
		}
		else{
		 pidpara->Ui = (s32)(dwAux);
		}
  }
  // Differential term computation
  {
		s32 wtemp;
		
		wtemp = pidpara->Err - pidpara->Up1;
#if (PID_REZ == PID_REZ_Q13)		
		pidpara->Ud = (((s32)(pidpara->Kd) * (s32)(wtemp)) >> HS_QFORMAT);
#else
		pidpara->Ud = (((s64)(pidpara->Kd) * (s64)(wtemp)) >> QFORMAT);
#endif
		pidpara->Up1 = pidpara->Err;    // store value 
  }
  houtput_32 = (pidpara->Up + pidpara->Ui + pidpara->Ud); 

	if (houtput_32 >= pidpara->OutMax){
			pidpara->Out = (pidpara->OutMax);		  			 	
	}
	else if (houtput_32 < pidpara->OutMin){
			pidpara->Out = (pidpara->OutMin);
	}
	else{
			pidpara->Out = (houtput_32);
	}
}

/*******************************************
OPEN_LOOP_STARTUP_FUNC
*******************************************/
void OPEN_LOOP_STARTUP_FUNC(IF_START_PARA *Ifstart_para)
{
	s16 Startup_cur_temp = 0;
	
	switch (Ifstart_para -> IFstate)
	{
	case IF_Init:
		if(Ifstart_para ->IFcmddir == 0){
			Ifstart_para -> isq_ref = Ifstart_para -> init_cur;
			Ifstart_para ->isq_ref_buf = ((Ifstart_para -> isq_ref)<<9);
		}
		else if(Ifstart_para ->IFcmddir == 1){
			Ifstart_para -> isq_ref = -Ifstart_para -> init_cur;
			Ifstart_para ->isq_ref_buf = ((Ifstart_para -> isq_ref)<<9);
		}
		Ifstart_para ->delta_theta = Ifstart_para ->init_delta_theta * 32767;
		Ifstart_para -> IFstate = IF_Startup;
		break;
	case IF_Startup:
		//Startup 1 - 5 state
		switch(Ifstart_para ->IFstartupstate)
		{
			case IF_Startup_State1:
				Ifstart_para ->delta_theta_step = Ifstart_para -> delta_theta_step1;
				Ifstart_para ->Syn_delta_theta = Ifstart_para ->Syn_delta_theta1;
				Ifstart_para ->Startup_cur = Ifstart_para ->Startup_cur1;
				Ifstart_para -> IStart_Step = Ifstart_para ->IStart_Step1;
				Ifstart_para ->Startup_duration_limit =  Ifstart_para ->Startup_duration1;
				break;
			case IF_Startup_State2:
				Ifstart_para ->delta_theta_step = Ifstart_para -> delta_theta_step2;
				Ifstart_para ->Syn_delta_theta = Ifstart_para ->Syn_delta_theta2;
				Ifstart_para ->Startup_cur = Ifstart_para ->Startup_cur2;
				Ifstart_para -> IStart_Step = Ifstart_para ->IStart_Step2;
				Ifstart_para ->Startup_duration_limit =  Ifstart_para ->Startup_duration2;
				break;
			case IF_Startup_State3:
				Ifstart_para ->delta_theta_step = Ifstart_para -> delta_theta_step3;
				Ifstart_para ->Syn_delta_theta = Ifstart_para ->Syn_delta_theta3;
				Ifstart_para ->Startup_cur = Ifstart_para ->Startup_cur3;
				Ifstart_para -> IStart_Step = Ifstart_para ->IStart_Step3;
				Ifstart_para ->Startup_duration_limit =  Ifstart_para ->Startup_duration3;
				break;
			case IF_Startup_State4:
				Ifstart_para ->delta_theta_step = Ifstart_para -> delta_theta_step4;
				Ifstart_para ->Syn_delta_theta = Ifstart_para ->Syn_delta_theta4;
				Ifstart_para ->Startup_cur = Ifstart_para ->Startup_cur4;
				Ifstart_para -> IStart_Step = Ifstart_para ->IStart_Step4;
				Ifstart_para ->Startup_duration_limit =  Ifstart_para ->Startup_duration4;
				break;
			case IF_Startup_State5:
				Ifstart_para ->delta_theta_step = Ifstart_para -> delta_theta_step5;
				Ifstart_para ->Syn_delta_theta = Ifstart_para ->Syn_delta_theta5;
				Ifstart_para ->Startup_cur = Ifstart_para ->Startup_cur5;
				Ifstart_para -> IStart_Step = Ifstart_para ->IStart_Step5;
				Ifstart_para ->Startup_duration_limit =  Ifstart_para ->Startup_duration5;
				break;	
		}
		
		// speed increase angle variation
		if((Ifstart_para ->delta_theta>>QFORMAT) < Ifstart_para ->Syn_delta_theta){
			Ifstart_para ->delta_theta += Ifstart_para ->delta_theta_step;
			if((Ifstart_para ->delta_theta>>QFORMAT) > Ifstart_para ->Syn_delta_theta)
					Ifstart_para ->delta_theta = (Ifstart_para ->Syn_delta_theta)<<QFORMAT;
		}
		else if((Ifstart_para ->delta_theta>>QFORMAT) > Ifstart_para ->Syn_delta_theta){
			Ifstart_para ->delta_theta -= Ifstart_para ->delta_theta_step;
			if((Ifstart_para ->delta_theta>>QFORMAT) < Ifstart_para ->Syn_delta_theta)
					Ifstart_para ->delta_theta = Ifstart_para ->Syn_delta_theta<<QFORMAT;	
		}
		
		// If the command is forward, increasing the angle, and vice versa
		if (Ifstart_para ->IFcmddir == 0)
			Ifstart_para ->elec_theta += ((Ifstart_para ->delta_theta)>>QFORMAT);
		else if (Ifstart_para ->IFcmddir == 1)
			Ifstart_para ->elec_theta -= ((Ifstart_para ->delta_theta)>>QFORMAT);				
		
		//I Command Ramp 
		if(Ifstart_para ->IFcmddir == 0){
			Startup_cur_temp = Ifstart_para ->Startup_cur;
		}
		else if(Ifstart_para ->IFcmddir == 1){
			Startup_cur_temp = -Ifstart_para ->Startup_cur;		
		}
			
		if(Ifstart_para -> isq_ref < Startup_cur_temp)
		{
			Ifstart_para ->isq_ref_buf += Ifstart_para -> IStart_Step;
			Ifstart_para -> isq_ref = (Ifstart_para ->isq_ref_buf>>9);
			if(Ifstart_para -> isq_ref > Startup_cur_temp)
				Ifstart_para -> isq_ref = Startup_cur_temp;
		}
		else if(Ifstart_para -> isq_ref > Startup_cur_temp)
		{
			Ifstart_para ->isq_ref_buf -= (Ifstart_para -> IStart_Step);
			Ifstart_para -> isq_ref = (Ifstart_para ->isq_ref_buf>>9);
			if(Ifstart_para -> isq_ref < Startup_cur_temp)
				Ifstart_para -> isq_ref = Startup_cur_temp;
		}

		//Startup 1 - 5 state update
		if (++Ifstart_para ->Startup_duration_cnt > (Ifstart_para ->Startup_duration_limit))
		{
			Ifstart_para ->Startup_duration_cnt = 0;
			Ifstart_para ->IFstartupstate += 1;
			if(Ifstart_para ->IFstartupstate == 6)
			{
				Ifstart_para -> IFstate = IF_SynDelay;
				Ifstart_para ->IFstartupstate = IF_Startup_State1;
			}				
		}		
		break;
	case IF_SynDelay:
		/* After reaching the set speed, it is synchronized
		for a period of time to enter into the sensorless control */

		if (Ifstart_para ->IFcmddir == 0){
			Ifstart_para ->elec_theta += ((Ifstart_para ->delta_theta)>>QFORMAT);	
		}
		else if (Ifstart_para ->IFcmddir == 1){
			Ifstart_para ->elec_theta -= ((Ifstart_para ->delta_theta)>>QFORMAT);
		}
		
		if(++Ifstart_para ->Syndelay_cnt > Ifstart_para ->Syn_delay_Time){
			Ifstart_para ->Syndelay_cnt = 0;
			Ifstart_para -> IFstate = IF_IFEND;
		}			
		break;
	case IF_IFEND:
			
		break;
	default:
		break;
	}
}

/*******************************************
ONE_STAGE_OPEN_LOOP_STARTUP_FUNC
*******************************************/
#if 0
void ONE_STAGE_OPEN_LOOP_STARTUP_FUNC(IF_START_PARA *Ifstart_para){
	s16 Startup_cur_temp = 0;
	switch (Ifstart_para->IFstate)
	{
		case IF_Init:
			if(Ifstart_para->IFcmddir == 0){
				Ifstart_para->isq_ref =Ifstart_para->init_cur;
				Ifstart_para->isq_ref_buf = ((Ifstart_para->isq_ref)<<9);
			}
			else if(Ifstart_para->IFcmddir == 1){
				Ifstart_para->isq_ref = -Ifstart_para->init_cur;
				Ifstart_para->isq_ref_buf = ((Ifstart_para->isq_ref)<<9);
			}
			Ifstart_para->delta_theta = Ifstart_para->init_delta_theta * 32767;
			Ifstart_para->IFstate = IF_Startup;
			break;
		case IF_Startup:
			if((Ifstart_para->delta_theta>>QFORMAT) < Ifstart_para->Syn_delta_theta1){
				Ifstart_para->delta_theta += Ifstart_para->delta_theta_step1;
				if((Ifstart_para->delta_theta>>QFORMAT) > Ifstart_para->Syn_delta_theta1)
						Ifstart_para->delta_theta = (Ifstart_para->Syn_delta_theta1)<<QFORMAT;
			}
			else if((Ifstart_para->delta_theta>>QFORMAT) > Ifstart_para->Syn_delta_theta1){
				Ifstart_para->delta_theta -= Ifstart_para->delta_theta_step1;
				if((Ifstart_para->delta_theta>>QFORMAT) < Ifstart_para->Syn_delta_theta1)
						Ifstart_para->delta_theta = Ifstart_para->Syn_delta_theta1<<QFORMAT;	
			}

			// If the command is forward, increasing the angle, and vice versa
			if (Ifstart_para->IFcmddir == 0)
				Ifstart_para->elec_theta += ((Ifstart_para->delta_theta)>>QFORMAT);
			else if (Ifstart_para->IFcmddir == 1)
				Ifstart_para->elec_theta -= ((Ifstart_para->delta_theta)>>QFORMAT);			
			
			//I Command Ramp 
			if(Ifstart_para->IFcmddir == 0){
				Startup_cur_temp = Ifstart_para->Startup_cur1;
			}
			else if(Ifstart_para->IFcmddir == 1){
				Startup_cur_temp = -Ifstart_para->Startup_cur1;		
			}
				
			if(Ifstart_para->isq_ref < Startup_cur_temp)
			{
				Ifstart_para->isq_ref_buf += Ifstart_para->IStart_Step1;
				Ifstart_para->isq_ref = (Ifstart_para->isq_ref_buf>>9);
				if(Ifstart_para->isq_ref > Startup_cur_temp)
					Ifstart_para->isq_ref = Startup_cur_temp;
			}
			else if(Ifstart_para->isq_ref > Startup_cur_temp)
			{
				Ifstart_para->isq_ref_buf -= (Ifstart_para->IStart_Step1);
				Ifstart_para->isq_ref = (Ifstart_para->isq_ref_buf>>9);
				if(Ifstart_para->isq_ref < Startup_cur_temp)
					Ifstart_para->isq_ref = Startup_cur_temp;
			}
			
			//Startup state update
			if (++Ifstart_para->Startup_duration_cnt > (Ifstart_para->Startup_duration1))
			{
				Ifstart_para->Startup_duration_cnt = 0;
				Ifstart_para->IFstate = IF_SynDelay;			
			}
			break;
		case IF_SynDelay:
			/* After reaching the set speed, it is synchronized
			for a period of time to enter into the sensorless control */
			if (Ifstart_para ->IFcmddir == 0){
				Ifstart_para ->elec_theta += ((Ifstart_para ->delta_theta)>>QFORMAT);	
			}
			else if (Ifstart_para ->IFcmddir == 1){
				Ifstart_para ->elec_theta -= ((Ifstart_para ->delta_theta)>>QFORMAT);
			}
		
			if(++Ifstart_para ->Syndelay_cnt > Ifstart_para ->Syn_delay_Time){
				Ifstart_para ->Syndelay_cnt = 0;
				Ifstart_para -> IFstate = IF_IFEND;
			}	
			break;
		case IF_IFEND:
			break;
		default:
			break;
	}
}
#endif

/**********************************************
* Function Name :	InitFOCPARA
* Description :		Initialize FOC parameter that user define 
*
**********************************************/
void InitFOCPARA(void)
{
	//SVPWM
	focdataindex4.svpwm1.Mode =  SVPWM_MODE;
	focdataindex4.svpwm1.TSAMP = ITSAMP;
	focdataindex4.svpwm1.Sector_DET_CNT_LOW_LIM = SEC_CHG_CNT_LOW_LIM;
	//CurrentSample
	focdataindex15.cursamp1.I_SAMPK = ISAMPK;
	//Id PID
	focdataindex7.pidid1.OutMax = ID_PID_OUTMAX;
  focdataindex7.pidid1.OutMin = ID_PID_OUTMIN;
	focdataindex7.pidid1.Kp = ID_PID_KP;
	focdataindex7.pidid1.Ki = ID_PID_KI;
  focdataindex7.pidid1.Kd = ID_PID_KD;
	focdataindex7.pidid1.Integral_OutMax = ID_PID_INTEGRAL_OUTMAX;
	focdataindex7.pidid1.Integral_OutMin = ID_PID_INTEGRAL_OUTMIN;
	//Iq PID
	focdataindex8.pidiq1.OutMax = IQ_PID_OUTMAX;
  focdataindex8.pidiq1.OutMin = IQ_PID_OUTMIN;
	focdataindex8.pidiq1.Kp = IQ_PID_KP;
	focdataindex8.pidiq1.Ki = IQ_PID_KI;
  focdataindex8.pidiq1.Kd = IQ_PID_KD;
	focdataindex8.pidiq1.Integral_OutMax = IQ_PID_INTEGRAL_OUTMAX;
	focdataindex8.pidiq1.Integral_OutMin = IQ_PID_INTEGRAL_OUTMIN;
	//Current Control Reference	
	focdataindex2.mCtrlp1.IQ_CMD = INIT_IQCMD;
	focdataindex2.mCtrlp1.Iq_risingstep = IQ_RISINGSTEP;
	focdataindex2.mCtrlp1.Iq_fallingstep = IQ_FALLINGSTEP;
	focdataindex2.mCtrlp1.Id_risingstep = ID_RISINGSTEP;
	focdataindex2.mCtrlp1.Id_fallingstep = ID_FALLINGSTEP;
	//Speed Control Reference
	focdataindex2.mCtrlp1.speed_control_tick = CURCTRL_TICKS_PER_SPDCTRL;
	focdataindex2.mCtrlp1.Spd_CMD = INIT_SPDCMD;
	focdataindex2.mCtrlp1.Spd_risingstep = SPDCMD_RISINGSTEP;
	focdataindex2.mCtrlp1.Spd_fallingstep = SPDCMD_FALLINGSTEP;
	//SLESS SPD PID
	focdataindex10.pidslessspd1.Kp = SLESSSPD_PID_KP;
	focdataindex10.pidslessspd1.OutMax = SLESSSPD_PID_OUTMAX;
  focdataindex10.pidslessspd1.OutMin = SLESSSPD_PID_OUTMIN;
	focdataindex10.pidslessspd1.Ki = SLESSSPD_PID_KI;
  focdataindex10.pidslessspd1.Kd = SLESSSPD_PID_KD;
	focdataindex10.pidslessspd1.Integral_OutMax = SLESSSPD_PID_INTEGRAL_OUTMAX;
	focdataindex10.pidslessspd1.Integral_OutMin = SLESSSPD_PID_INTEGRAL_OUTMIN;
	//HALL SPD PID
	focdataindex9.pidhallspd1.Kp = SPD_PID_KP;
	focdataindex9.pidhallspd1.OutMax = SPD_PID_OUTMAX;
  focdataindex9.pidhallspd1.OutMin = SPD_PID_OUTMIN;
	focdataindex9.pidhallspd1.Ki = SPD_PID_KI;
  focdataindex9.pidhallspd1.Kd = SPD_PID_KD;
	focdataindex9.pidhallspd1.Integral_OutMax = SPD_PID_INTEGRAL_OUTMAX;
	focdataindex9.pidhallspd1.Integral_OutMin = SPD_PID_INTEGRAL_OUTMIN;
	//Silding Mode Observer
	focdataindex12.posest_smc1.Kslide = KSLIDE;
	focdataindex12.posest_smc1.Kslf_Gain = KSLF_GAIN;
	focdataindex12.posest_smc1.Kslf = KSLF;
	focdataindex12.posest_smc1.MaxErr = MAXERR;
	focdataindex12.posest_smc1.Fsmopos = FSMOPOS_R;
	focdataindex12.posest_smc1.Gsmopos = GSMOPOS_R;
	focdataindex12.posest_smc1.dtheta_wma = SMO_DTHETA_WMA;
	focdataindex12.posest_smc1.SpdGain1 = SMO_SPD_GAIN1;
	focdataindex12.posest_smc1.SpdGain2 = SMO_SPD_GAIN2;
	focdataindex12.posest_smc1.SpdGain_temp = SMO_SPD_GAIN;
	focdataindex12.posest_smc1.spd_calc_cnt_limit = SMO_SPD_CNT_LIM;
	focdataindex12.posest_smc1.Kslf_Offset = KSLF_OFFSET;
	focdataindex12.posest_smc1.Gsmopos_gain1 = ADAP_GSMOPOS_GAIN;
	focdataindex12.posest_smc1.con2clo_theta_thres = CON2CLO_THETA_ERROR;
	focdataindex12.posest_smc1.con2clo_period = CON2CLO_PERIOD;
	focdataindex12.posest_smc1.con2clo_gain1 = CON2CLO_GAIN1;
	focdataindex12.posest_smc1.con2clo_gain2 = CON2CLO_GAIN2;
	focdataindex12.posest_smc1.con2clo_dtheta_wma = CON2CLO_DTHETA_WMA;
	focdataindex12.posest_smc1.delta_dtheta_thr = SMO_DTHETA_THR;
	focdataindex12.posest_smc1.inv_maxerr = INV_MAXERR;
	focdataindex12.posest_smc1.observer_shift_gain = FG_RIGHT_SHITFT_VAL;
	focdataindex12.posest_smc1.nonlinear_conn_theta_err_gain = NONLINEAR_CONN_THETA_ERROR_GAIN;
	focdataindex12.posest_smc1.nonlinear_conn_delta_theta_gain = NONLINEAR_CONN_DELTA_THETA_GAIN;
	//Real Position Observer
	focdataindex20.rpo_para.dtheta_wma = RPO_DTHETA_WMA;
	focdataindex20.rpo_para.SpdGain_temp = SMO_SPD_GAIN;
	focdataindex20.rpo_para.spd_calc_cnt_limit = SMO_SPD_CNT_LIM;
	focdataindex20.rpo_para.bemf_filter_weight = BEMF_FILTER_WEIGHT;
	focdataindex20.rpo_para.delta_dtheta_thr = RPO_DTHETA_THR;
	//IF Startup
	focdataindex13.IFstart1.Syn_delay_Time = IF_SYN_DELAY_TIME;
	focdataindex13.IFstart1.delta_theta_step1 = IF_DELTA_THETA_STEP1;
	focdataindex13.IFstart1.delta_theta_step2 = IF_DELTA_THETA_STEP2;
	focdataindex13.IFstart1.delta_theta_step3 = IF_DELTA_THETA_STEP3;
	focdataindex13.IFstart1.delta_theta_step4 = IF_DELTA_THETA_STEP4;
	focdataindex13.IFstart1.delta_theta_step5 = IF_DELTA_THETA_STEP5;
	focdataindex13.IFstart1.Syn_delta_theta1 = IF_SYN_DELTA_THETA1;
	focdataindex13.IFstart1.Syn_delta_theta2 = IF_SYN_DELTA_THETA2;	
	focdataindex13.IFstart1.Syn_delta_theta3 = IF_SYN_DELTA_THETA3;	
	focdataindex13.IFstart1.Syn_delta_theta4 = IF_SYN_DELTA_THETA4;	
	focdataindex13.IFstart1.Syn_delta_theta5 = IF_SYN_DELTA_THETA5;	
	focdataindex13.IFstart1.Startup_cur1 = IF_STARTUP_CUR1;
	focdataindex13.IFstart1.Startup_cur2 = IF_STARTUP_CUR2;
	focdataindex13.IFstart1.Startup_cur3 = IF_STARTUP_CUR3;
	focdataindex13.IFstart1.Startup_cur4 = IF_STARTUP_CUR4;
	focdataindex13.IFstart1.Startup_cur5 = IF_STARTUP_CUR5;
	focdataindex13.IFstart1.IStart_Step1 = IF_ISTART_STEP1;
	focdataindex13.IFstart1.IStart_Step2 = IF_ISTART_STEP2;
	focdataindex13.IFstart1.IStart_Step3 = IF_ISTART_STEP3;
	focdataindex13.IFstart1.IStart_Step4 = IF_ISTART_STEP4;
	focdataindex13.IFstart1.IStart_Step5 = IF_ISTART_STEP5;
	focdataindex13.IFstart1.Startup_duration1 = IF_STARTUP_DURATION1_TIME;
	focdataindex13.IFstart1.Startup_duration2 = IF_STARTUP_DURATION2_TIME;
	focdataindex13.IFstart1.Startup_duration3 = IF_STARTUP_DURATION3_TIME;
	focdataindex13.IFstart1.Startup_duration4 = IF_STARTUP_DURATION4_TIME;
	focdataindex13.IFstart1.Startup_duration5 = IF_STARTUP_DURATION5_TIME;
	focdataindex13.IFstart1.init_cur = IF_INIT_CUR;
	focdataindex13.IFstart1.init_delta_theta = IF_INIT_DELTA_THETA;
	focdataindex13.IFstart1.IFADV_normal_time = ADV_STARTUP_NORMAL_TIME;
	focdataindex13.IFstart1.IFADV_detect_time = ADV_STARTUP_DETECT_TIME;
	focdataindex13.IFstart1.IFADV_delta_theta_acc_thr = ADV_STARTUP_DELTA_THETA_ACC_THR;
	focdataindex13.IFstart1.IFADV_delta_theta_thr = ADV_STARTUP_DELTA_THETA_THR;
	focdataindex13.IFstart1.IFADV_det_delta_theta_thr = ADV_STARTUP_DET_DELTA_THETA_THR;
	focdataindex2.mCtrlp1.IF_Startup_Rate = ADV_STARTUP_RATE;
	//Sensorless Alignment
	focdataindex14.Align1.AlignCur = SLESS_ALIGN_CUR;
	focdataindex14.Align1.Align_vol_duty = SLESS_ALIGN_DUTY_CYCLE;
	focdataindex14.Align1.Align_time = SLESS_ALIGN_TIME;
	focdataindex14.Align1.AlignCur2 = SLESS_ALIGN2_CUR;
	focdataindex14.Align1.Align_vol_duty2 = SLESS_ALIGN2_DUTY_CYCLE;
	focdataindex14.Align1.Align_time2 = SLESS_ALIGN2_TIME;
	//Sensorless Control
	focdataindex2.mCtrlp1.SynSpd_H = SENSORLESS_SYNSPD_H;
	focdataindex2.mCtrlp1.SynSpd_L = SENSORLESS_SYNSPD_L;
	focdataindex2.mCtrlp1.Motor_Brake_Spd = MBRAKE_SPD_LEVEL;
	focdataindex2.mCtrlp1.Startup_Spd_level= STARTUP_SPD_LEVEL;
	focdataindex2.mCtrlp1.StartupDelayCntLimit = SENSORLESS_STARTUP_DELAY_CNT;
	focdataindex2.mCtrlp1.startupspd_det_time = STARTUPSPD_DET_TIME;
	focdataindex2.mCtrlp1.high_spddet_cnt_limit = SENSORLESS_HIGHSPDDET_CNT;
	focdataindex2.mCtrlp1.low_spddet_cnt_limit = SENSORLESS_LOWSPDDET_CNT;
	focdataindex2.mCtrlp1.sless_dirchg_mbrake_cnt_limit = STARTUPSPD_DET_TIME;
	focdataindex2.mCtrlp1.OverSpeedLevel = OVER_SPD_LEVEL;
	focdataindex2.mCtrlp1.OverSpeedCntlimit = SENSORLESS_OVERSPD_CNT;
	focdataindex2.mCtrlp1.onfly_spd_det_time = ONFLY_SPD_DET_TIME;
	focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr = MOTOR_STAND_STILL_BEMF_THR;
	focdataindex2.mCtrlp1.Id_err_thr = IDERR_THR;
	focdataindex2.mCtrlp1.on_fly_max_spd = ON_FLY_STARTUP_MAX_SPEED;
	//Motor Control Flag
	focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl = CUR_CONTROL_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl = SPD_CONTROL_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.SensorMode = SENSORMODE;
	focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart = MOTORSTART_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.ThetaComp = THETA_COMP_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.KSLFAdpt = KSLF_ADAPTIVE_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.IPD = IPD_EN;
	focdataindex2.mCtrlp1.mCtrlflag.bits.Align = ALIGN_EN;
	//Protection Function Enable
	focdataindex2.mCtrlp1.protflag.bits.SpeedErrorEN = SPDERR_PROT_EN;
	focdataindex2.mCtrlp1.protflag.bits.HallCodeErrorEN = HALLERROR_PRT;
	focdataindex2.mCtrlp1.protflag.bits.BlockErrorEN = BRP_SW;
	focdataindex2.mCtrlp1.protflag.bits.OverVoltageErrorEN = VDC_OVP_SW;
	focdataindex2.mCtrlp1.protflag.bits.UnderVoltageErrorEN = VDC_UVP_SW;
	focdataindex2.mCtrlp1.protflag.bits.OverCurrentErrorEN = OCP_SW;
	focdataindex2.mCtrlp1.protflag.bits.OverTempErrorEN = OTP_SW;
	focdataindex2.mCtrlp1.protflag.bits.LackPhaseErrorEN = PHASELACK_CHECK_SW;
	//Hall Base Para.
#ifdef HALL_CTRL
	focdataindex16.hpara1.HallSector_Table[0] = Hall_0_Sector;
	focdataindex16.hpara1.HallSector_Table[1] = Hall_1_Sector;
	focdataindex16.hpara1.HallSector_Table[2] = Hall_2_Sector;
	focdataindex16.hpara1.HallSector_Table[3] = Hall_3_Sector;
	focdataindex16.hpara1.HallSector_Table[4] = Hall_4_Sector;
	focdataindex16.hpara1.HallSector_Table[5] = Hall_5_Sector;
	focdataindex16.hpara1.HallSector_Table[6] = Hall_6_Sector;
	focdataindex16.hpara1.HallSector_Table[7] = Hall_7_Sector;
	focdataindex16.hpara1.S1_DEG = SEC_1_DEG;
	focdataindex16.hpara1.S2_DEG = SEC_2_DEG;
	focdataindex16.hpara1.S3_DEG = SEC_3_DEG;
	focdataindex16.hpara1.S4_DEG = SEC_4_DEG;
	focdataindex16.hpara1.S5_DEG = SEC_5_DEG;
	focdataindex16.hpara1.S6_DEG = SEC_6_DEG;
	focdataindex16.hpara1.Spd_K_1 = SPDK1;
	focdataindex16.hpara1.Spd_K_2 = SPDK2;
	focdataindex16.hpara1.Spd_K_3 = SPDK3;
	focdataindex16.hpara1.Spd_K_4 = SPDK4;
	focdataindex16.hpara1.Spd_K_5 = SPDK5;
	focdataindex16.hpara1.Spd_K_6 = SPDK6;
	focdataindex16.hpara1.K_comp = KCOMP;
	focdataindex16.hpara1.SpdLim = SPDLIM;
	focdataindex16.hpara1.wma = HALL_SPD_WMA;
	focdataindex16.hpara1.ThetaK = THETAK;
	focdataindex16.hpara1.HallErrDetEnFlag = HALLERROR_PRT;
	focdataindex16.hpara1.DIR_CHG_Theta_Offset = HALL_DIRCHG_THETA_OFFSET;
	focdataindex16.hpara1.startup_lead_theta = HALL_STARTUP_LEAD_THETA;
#endif
	//Electrical Theta Compensation
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP1 = K_THETACOMP1;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP2 = K_THETACOMP2;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP3 = K_THETACOMP3;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP4 = K_THETACOMP4;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP5 = K_THETACOMP5;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP6 = K_THETACOMP6;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP7 = K_THETACOMP7;
	focdataindex2.mCtrlp1.ThetaCompPara.K_ThetaCOMP8 = K_THETACOMP8;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec1 = THETA_COMP_SPD1;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec2 = THETA_COMP_SPD2;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec3 = THETA_COMP_SPD3;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec4 = THETA_COMP_SPD4;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec5 = THETA_COMP_SPD5;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec6 = THETA_COMP_SPD6;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec7 = THETA_COMP_SPD7;
	focdataindex2.mCtrlp1.ThetaCompPara.SpdSec8 = THETA_COMP_SPD8;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp1Max = THETA_COMP1_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp2Max = THETA_COMP2_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp3Max = THETA_COMP3_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp4Max = THETA_COMP4_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp5Max = THETA_COMP5_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp6Max = THETA_COMP6_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp7Max = THETA_COMP7_MAX;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp8Max = THETA_COMP8_MAX;
	focdataindex2.mCtrlp1.ThetaCompStep = THETA_COMP_STEP;
	//System Information
	focdataindex2.mCtrlp1.mCtrl_fail_times = 0;
	focdataindex2.mCtrlp1.mCtrl_fail_times_limit = MCTRL_FAULT_RESTART_TIMES;
	focdataindex2.mCtrlp1.restart_waiting_cnt_limit = MCTRL_FAULT_WAITTING_CNT_LIMIT;
	//IPD
	focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt_limit =  FOC_TICKS_PER_IPDHIGHREF;
	focdataindex2.mCtrlp1.IPDpara.IPDtheta_change_cnt_limit = FOC_TICKS_PER_IPDLOWREF;	
	focdataindex2.mCtrlp1.IPDpara.IPDIdcur = IPD_CUR;
	focdataindex2.mCtrlp1.IPDpara.ipdflag.bits.IPD_4Pulse_FLAG = IPD_4PULSE_EN;
	focdataindex2.mCtrlp1.IPDpara.ipdflag2.bits.IPD_MAX_CHK_FLAG = IPD_ID_CHK_FLAG;
	focdataindex2.mCtrlp1.IPDpara.Idget_start_point = IPD_CUR_GET_START_POINT;
	focdataindex2.mCtrlp1.IPDpara.Idget_end_point = IPD_CUR_GET_END_POINT;
	focdataindex2.mCtrlp1.IPDpara.ipdflag.bits.IPD_MODE = IPD_CUR_EN; 
	//Block Rotor Portection(Hall Based)
	focdataindex2.mCtrlp1.BlockRotorCntlimit = BRP_Time;
	//Protection Mechanism Control
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.ovp_mech = VDC_OVP_PrtMech;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.uvp_mech = VDC_UVP_PrtMech;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.otp_mech = OTP_PrtMech;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.blockrotor_mech = BRP_PrtMech;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.hallerr_mech = HALLERROR_PrtMech;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.mCtlrfault_always_restart = MCTRL_FAULT_ALWAYS_RESTART;
	focdataindex2.mCtrlp1.prot_mech_ctrl.bits.spderr_mech = SPDERR_PrtMech;
	//Motor Control Flag3
	focdataindex2.mCtrlp1.mCtrlflag3.bits.IPDMode_EN = IPD_MODE_EN;
	focdataindex2.mCtrlp1.mCtrlflag3.bits.IFMode_EN = IF_MODE_EN;
	focdataindex2.mCtrlp1.GSMOPOS_Adpt = GSMOPOS_ADAPTIVE_FALG;
	//Deadband compensation
	focdataindex18.dbcomp_para.dbc_gain = DBC_GAIN;
	focdataindex18.dbcomp_para.dbc_wma = DBC_CUR_WMA;
	focdataindex18.dbcomp_para.dbc_ref_low_spd = DBC_LSPD_LEVEL;
	focdataindex18.dbcomp_para.dbc_ref_high_spd = DBC_HSPD_LEVEL;
	//Current loop decouple variable
	focdataindex19.decp_para.wr_lq_iq_g = WR_LQ_IQ_G;
	focdataindex19.decp_para.wr_ld_id_g = WR_LD_ID_G;
	focdataindex19.decp_para.wr_lamda_g = WR_LAMDA_G;
	//Active brake
	focdataindex2.mCtrlp1.Active_BRK_EN = ACTIVE_BRAKE_EN;
	focdataindex2.mCtrlp1.active_brake_lowerlim_spd = ACTIVE_BRAKE_LOWER_SPD;
	focdataindex2.mCtrlp1.active_brake_spd_dettime = ACTIVE_BRAKE_SPD_DET_TIME;
	focdataindex2.mCtrlp1.active_brake_timeout = ACTIVE_BRAKE_TIME_OUT;
	focdataindex2.mCtrlp1.actbrake_curloop_tick = ACTIVE_BRAKE_CURLOOP_TICK;
	focdataindex2.mCtrlp1.actbrake_cur_limit = ACTIVE_BRAKE_CUR_LIM;
	focdataindex2.mCtrlp1.actbrake_cur_ramp	= ACTIVE_BRAKE_CUR_RAMP;
	//Bemf-brake
	focdataindex2.mCtrlp1.bemf_brake_limited_time = BEMF_BRAKE_TIME_OUT;
	//Connection limited time
	focdataindex2.mCtrlp1.connect_lim_time = CON2CLO_LIM_TIME;
	//Front closed loop limited time
	focdataindex2.mCtrlp1.front_clo_lim_time = FRONT_CLO_LIM_TIME;
	//Power limit
	focdataindex2.mCtrlp1.IDC_FGAIN = DC_CUR_FILTER_WEIGHT;
	focdataindex2.mCtrlp1.POW_CTRL_EN = POW_CTRL_ENABLE;
	focdataindex2.mCtrlp1.pow_lim_cur = POW_LIM_CUR;
	focdataindex2.mCtrlp1.pow_lim_cur_step = POW_LIM_CUR_STEP;
	focdataindex2.mCtrlp1.pow_lim_vol = DC_Voltage_Rated_Digital;
	//Phase Lack Check
	focdataindex2.mCtrlp1.PhaseLack_check_CURlevel = PHASELACK_CHECK_LEVEL;
	focdataindex2.mCtrlp1.PhaseLack_check_highpulse_cnt = FOC_TICKS_PER_PHASELACK_CHECK_HIGHPULSE;
	focdataindex2.mCtrlp1.PhaseLack_check_lowpulse_cnt = FOC_TICKS_PER_PHASELACK_CHECK_HIGHPULSE;
	focdataindex2.mCtrlp1.PhaseLack_check_OverCURlevel_cnt = FOC_TICKS_PER_PHASELACK_CHECK_OVERCUR;
	focdataindex2.mCtrlp1.PhaseLack_check_CURCommand = PHASELACK_CHECK_CUR;
	//Flux Weakening
	focdataindex21.fw_para.pid_para.OutMax = FW_PI_OUTMAX;
  focdataindex21.fw_para.pid_para.OutMin = FW_PI_OUTMIN;
	focdataindex21.fw_para.pid_para.Kp = FW_PI_KP;
	focdataindex21.fw_para.pid_para.Ki = FW_PI_KI;
  focdataindex21.fw_para.pid_para.Kd = 0;
	focdataindex21.fw_para.pid_para.Integral_OutMax = FW_PI_INTEGRAL_OUTMAX;
	focdataindex21.fw_para.pid_para.Integral_OutMin = FW_PI_INTEGRAL_OUTMIN;
	focdataindex21.fw_para.Is_LIM = FW_IS_LIM;
	focdataindex21.fw_para.Id_LIM = FW_ID_LIM;
	focdataindex21.fw_para.Vs_Filter_Bandwidth = FW_VS_FILTER;
	focdataindex21.fw_para.Vs_Ref = FW_VSREF;
	//DC ripple supression
	focdataindex2.mCtrlp1.VDC_Based = DC_Voltage_Rated_Digital;
	//
	focdataindex2.mCtrlp1.IF_EN = IF_STARTUP_EN;
	focdataindex2.mCtrlp1.IALIGN_EN = SLESS_IALIGN;
	//NFO
	focdataindex22.nfo_para.gain_l_i = NFO_GAIN_L_I;
	focdataindex22.nfo_para.gain_r_i_t = NFO_GAIN_R_I_T;
	focdataindex22.nfo_para.gain_v_t = NFO_GAIN_V_T;
	focdataindex22.nfo_para.lamda_q = LAMDA_Q;
	focdataindex22.nfo_para.observer_gain = NFO_OBSERVER_GAIN;
}

/**********************************************
* Function Name :	InitSVPWM
* Description :		Initialize SVPWM  
*
**********************************************/
void InitSVPWM(void){
	focdataindex4.svpwm1.Taon = 0;
	focdataindex4.svpwm1.Tbon = 0;
	focdataindex4.svpwm1.Tcon = 0;	
	focdataindex4.svpwm1.Valpha = 0;
	focdataindex4.svpwm1.Vbeta = 0;
	focdataindex4.svpwm1.Sector = 0;
	focdataindex4.svpwm1.Vrx = 0;
	focdataindex4.svpwm1.Vry = 0;
	focdataindex4.svpwm1.Vrz = 0;
	focdataindex4.svpwm1.sv1 = 0;
	focdataindex4.svpwm1.sv2 = 0;
	focdataindex4.svpwm1.TaonACR = 0;
	focdataindex4.svpwm1.TaonCCR = 0;
	focdataindex4.svpwm1.TbonACR = 0;
	focdataindex4.svpwm1.TbonCCR = 0;
	focdataindex4.svpwm1.TconACR = 0;
	focdataindex4.svpwm1.TconCCR = 0;
	focdataindex4.svpwm1.OverCircleFlag = 0;
	focdataindex4.svpwm1.Taon_vol = 0;
	focdataindex4.svpwm1.Tbon_vol = 0;
	focdataindex4.svpwm1.Tcon_vol = 0;
	focdataindex4.svpwm1.Sector_DET_CNT = 0;
	focdataindex4.svpwm1.Last_Sector = 0;
}

/**********************************************
* Function Name :	InitINVPARK
* Description :		Initialize Inverse Park  
*
**********************************************/
void InitINVPARK(void){
	focdataindex3.invpark1.cos = 0;
	focdataindex3.invpark1.sin = 0;
	focdataindex3.invpark1.Valpha = 0;
	focdataindex3.invpark1.Vbeta = 0;
	focdataindex3.invpark1.Vd = 0;
	focdataindex3.invpark1.Vq = 0;
}

/**********************************************
* Function Name :	InitCLARK
* Description :		Initialize Clark 
*
**********************************************/
void InitCLARK(void){
	focdataindex6.clark1.Ia = 0;
	focdataindex6.clark1.Ib = 0;
	focdataindex6.clark1.Ic = 0;
	focdataindex6.clark1.Ialpha = 0;
	focdataindex6.clark1.Ibeta = 0;
}

/**********************************************
* Function Name :	InitPARK
* Description :		Initialize Park 
*
**********************************************/
void InitPARK(void){
	focdataindex5.park1.Id = 0;
	focdataindex5.park1.Iq = 0;
	focdataindex5.park1.Ialpha = 0;
	focdataindex5.park1.Ibeta = 0;
	focdataindex5.park1.sin = 0;
	focdataindex5.park1.cos = 0;
}

/**********************************************
* Function Name :	InitINVPARKLIM
* Description :		Initialize Inverse Park output limitation
*
**********************************************/
void InitINVPARKLIM(void){
	focdataindex2.mCtrlp1.vd_sum = 0;
	focdataindex2.mCtrlp1.vq_sum = 0;
	focdataindex11.iparklimit1.VdComponent = 0;
	focdataindex11.iparklimit1.VqComponent = 0;
	focdataindex11.iparklimit1.OverCircleFlag = 0;
}

/**********************************************
* Function Name :	InitCurSample
* Description :		Initialize current sampling parameter
*
**********************************************/
void InitCurSample(void){
	focdataindex15.cursamp1.IABUF = 0;
	focdataindex15.cursamp1.IBBUF = 0;
	focdataindex15.cursamp1.IAOffset = 0;
	focdataindex15.cursamp1.IBOffset = 0;
	focdataindex15.cursamp1.Ia = 0;
	focdataindex15.cursamp1.Ib = 0;
	focdataindex15.cursamp1.Ic = 0;
	focdataindex15.cursamp1.sector = 0;
}

/**********************************************
* Function Name :	InitIdPID
* Description :		Initialize PID Controller of Id loop
*
**********************************************/
void InitIdPID(void){
	focdataindex7.pidid1.Ref = 0;
	focdataindex7.pidid1.Fdb = 0;
	focdataindex7.pidid1.Err = 0;
  focdataindex7.pidid1.Up = 0;
  focdataindex7.pidid1.Ui = 0;
  focdataindex7.pidid1.Ud = 0;
  focdataindex7.pidid1.OutPresat = 0;
  focdataindex7.pidid1.Out = 0;
  focdataindex7.pidid1.SatErr = 0;
  focdataindex7.pidid1.Up1 = 0;
}

/**********************************************
* Function Name :	InitIqPID
* Description :		Initialize PID Controller of Iq loop
*
**********************************************/
void InitIqPID(void){
	focdataindex8.pidiq1.Ref = 0;
	focdataindex8.pidiq1.Fdb = 0;
	focdataindex8.pidiq1.Err = 0;
  focdataindex8.pidiq1.Up = 0;
  focdataindex8.pidiq1.Ui = 0;
  focdataindex8.pidiq1.Ud = 0;
  focdataindex8.pidiq1.OutPresat = 0;
  focdataindex8.pidiq1.Out = 0;
  focdataindex8.pidiq1.SatErr = 0;
  focdataindex8.pidiq1.Up1 = 0;
}

/**********************************************
* Function Name :	InitSLESS_SPDPID
* Description :		Initialize PID Controller of sensorless speed loop
*
**********************************************/
void InitSLESS_SPDPID(void)
{
	focdataindex10.pidslessspd1.Ref = 0;
	focdataindex10.pidslessspd1.Fdb = 0;
	focdataindex10.pidslessspd1.Err = 0;
  focdataindex10.pidslessspd1.Up = 0;
  focdataindex10.pidslessspd1.Ui = 0;
  focdataindex10.pidslessspd1.Ud = 0;
  focdataindex10.pidslessspd1.OutPresat = 0;
  focdataindex10.pidslessspd1.Out = 0;
  focdataindex10.pidslessspd1.SatErr = 0;
  focdataindex10.pidslessspd1.Up1 = 0;
}

/**********************************************
* Function Name :	InitHALL_SPDPID
* Description :		Initialize PID Controller of hall speed loop
*
**********************************************/
void InitHALL_SPDPID(void)
{
	focdataindex9.pidhallspd1.Ref = 0;
	focdataindex9.pidhallspd1.Fdb = 0;
	focdataindex9.pidhallspd1.Err = 0;
  focdataindex9.pidhallspd1.Up = 0;
  focdataindex9.pidhallspd1.Ui = 0;
  focdataindex9.pidhallspd1.Ud = 0;
  focdataindex9.pidhallspd1.OutPresat = 0;
  focdataindex9.pidhallspd1.Out = 0;
  focdataindex9.pidhallspd1.SatErr = 0;
  focdataindex9.pidhallspd1.Up1 = 0;
}

/**********************************************
* Function Name :	InitSMOPara
* Description :		Initialize sensorless sliding mode observer
*
**********************************************/
void InitSMOPara(void)
{
	focdataindex12.posest_smc1.Zalpha = 0;
	focdataindex12.posest_smc1.Zbeta = 0;
	focdataindex12.posest_smc1.EstIalpha = 0;
	focdataindex12.posest_smc1.EstIbeta = 0;
	focdataindex12.posest_smc1.Ealpha = 0;
	focdataindex12.posest_smc1.Ebeta = 0;
	focdataindex12.posest_smc1.Ealphaf = 0;
	focdataindex12.posest_smc1.Ebetaf = 0;
	focdataindex12.posest_smc1.EstTheta = 0;
	focdataindex12.posest_smc1.PreEstTheta = 0;
	focdataindex12.posest_smc1.dtheta = 0;
	focdataindex12.posest_smc1.filter_dtheta = 0;
	focdataindex12.posest_smc1.Spd_fbk = 0;
	focdataindex12.posest_smc1.Valpha = 0;
	focdataindex12.posest_smc1.Vbeta = 0;
	focdataindex12.posest_smc1.Ialpha = 0;
	focdataindex12.posest_smc1.Ibeta = 0;
	focdataindex12.posest_smc1.MOTOR_DIR = 2;
	focdataindex12.posest_smc1.posest_flag.all = 0;
	focdataindex12.posest_smc1.spd_calc_cnt = 0;
	focdataindex12.posest_smc1.filter_dtheta_temp = 0;
	focdataindex12.posest_smc1.VBus_value = 0;
	focdataindex12.posest_smc1.PreEstTheta2 = 0;
}

/**********************************************
* Function Name :	InitCON2CLOPara
* Description :		Initialize sensorless Connect state to Closedloop state related parameters 
*
**********************************************/
void InitCON2CLOPara(void){
	focdataindex12.posest_smc1.con2clo_theta_buf = 0;
	focdataindex12.posest_smc1.con2clo_theta_target = 0;
	focdataindex12.posest_smc1.con2clo_theta_diff = 0;
	focdataindex12.posest_smc1.con2clo_theta_diff2 = 0;
	focdataindex12.posest_smc1.con2clo_theta_ramp = 0;
	focdataindex12.posest_smc1.con2clo_delta_theta = 0;
	focdataindex12.posest_smc1.theta_diff_buf = 0;
	focdataindex12.posest_smc1.con2clo_cnt = 0;
	focdataindex12.posest_smc1.con2clo_fdtheta = 0;
}

/**********************************************
* Function Name :	InitRPOPara
* Description :		Initialize real position observer
*
**********************************************/
void InitRPOPara(void)
{
	focdataindex20.rpo_para.Ealphaf = 0;
	focdataindex20.rpo_para.Ebetaf = 0;
	focdataindex20.rpo_para.EstIalpha = 0;
	focdataindex20.rpo_para.EstIbeta = 0;
	focdataindex20.rpo_para.EstTheta = 0;
	focdataindex20.rpo_para.PreEstTheta = 0;
	focdataindex20.rpo_para.dtheta = 0;
	focdataindex20.rpo_para.Spd_fbk = 0;
	focdataindex20.rpo_para.spd_calc_cnt = 0;
	focdataindex20.rpo_para.MOTOR_DIR = 2;
	focdataindex20.rpo_para.rpo_flag.all = 0;
	focdataindex20.rpo_para.filter_dtheta_temp = 0;
}

/**********************************************
* Function Name :	InitIFStart
* Description :		Initialize IF startup parameter
*
**********************************************/
void InitIFStart(void)
{
	focdataindex13.IFstart1.IFstate = IF_Init;
	focdataindex13.IFstart1.IFstartupstate = IF_Startup_State1;
	focdataindex13.IFstart1.IFADVstate = IFADV_NORMAL;
	focdataindex13.IFstart1.IFcmddir = 2; //
	focdataindex13.IFstart1.Syn_delta_theta = 0;
	focdataindex13.IFstart1.isq_ref = 0;
	focdataindex13.IFstart1.elec_theta = 0;
	focdataindex13.IFstart1.delta_theta = 0;
	focdataindex13.IFstart1.delta_theta_step = 0;
	focdataindex13.IFstart1.Startup_cur = 0;
	focdataindex13.IFstart1.Syndelay_cnt = 0;
	focdataindex13.IFstart1.IStart_Step = 0;
	focdataindex13.IFstart1.isq_ref_buf = 0;
	focdataindex13.IFstart1.Startup_duration_limit = 0;
	focdataindex13.IFstart1.Startup_duration_cnt = 0;
	focdataindex13.IFstart1.IFADV_duration_cnt = 0;
	focdataindex13.IFstart1.IFADV_delta_theta_acc = 0;
	focdataindex13.IFstart1.IFADV_delta_theta = 0;
	focdataindex13.IFstart1.IFADV_smo_theta = 0;
	focdataindex13.IFstart1.IFADV_last_smo_theta = 0;
	focdataindex13.IFstart1.IFADV_last_delta_theta_acc = 0;
	focdataindex13.IFstart1.IF_ADV_FUNC_END_FLAG = 0;
	focdataindex13.IFstart1.IF_ADV_FUNC_END_FLAG2 = 0;
	focdataindex13.IFstart1.IFADV_startup_cur_step_acc = 0;
	focdataindex13.IFstart1.IFADV_delta_theta_acc2 = 0;
}

/**********************************************
* Function Name :	InitAlignmentPara
* Description :		Initialize alignment parameter of sensorless control 
*
**********************************************/
void InitAlignmentPara(void)
{
	focdataindex14.Align1.AlignPos = DEGREE_Q16(0.0);
	focdataindex14.Align1.AlignPos2 = DEGREE_Q16(60.0);
	focdataindex14.Align1.Align_Cnt = 0;
}

/**********************************************
* Function Name :	InitHallPara
* Description :		Initialize hall control related parameter
*
**********************************************/
#if HALL_CTRL
void InitHallPara(void)
{	
	focdataindex16.hpara1.CmdRotateDirection = Unknow;
	focdataindex16.hpara1.CurRotateDirection = Unknow;
	focdataindex16.hpara1.LastRotateDirection = Unknow;
	focdataindex16.hpara1.Hall_Code = Capture_HallValue();
	focdataindex16.hpara1.Sector = GetSector(&focdataindex16.hpara1);
	focdataindex16.hpara1.LastSector[0] = focdataindex16.hpara1.Sector;
	focdataindex16.hpara1.LastSector[1] = focdataindex16.hpara1.Sector;
	focdataindex2.mCtrlp1.HallSectorTemp = focdataindex16.hpara1.Sector;
	focdataindex16.hpara1.uc_flag = 0;	
	focdataindex16.hpara1.transPeriod = 0xFFFF;
	focdataindex16.hpara1.Spd_fbk = 0;
	focdataindex16.hpara1.Spd_freq = 0;
	focdataindex16.hpara1.H_EstTheta = 0;			
	focdataindex16.hpara1.theta_incr = 0;			
	GetRealRotorAngle(&focdataindex16.hpara1);				
	focdataindex16.hpara1.theta_err = 0;						
	focdataindex16.hpara1.Spd_K = 0;
	focdataindex16.hpara1.HallChangeCnt = 0;
	focdataindex16.hpara1.transPeriod_temp = 0;
	focdataindex16.hpara1.TimerCap_cnt = 0;
	focdataindex16.hpara1.HallErrFlag = 0;
	focdataindex16.hpara1.timer_cnt_buf[0] = 0;
	focdataindex16.hpara1.timer_cnt_buf[1] = 0;
	focdataindex16.hpara1.timer_cnt_buf[2] = 0;
	focdataindex16.hpara1.timer_cnt_buf[3] = 0;
	focdataindex16.hpara1.timer_cnt_buf[4] = 0;
}
#endif
/**********************************************
* Function Name :	IniMCTRLSTATE
* Description :		Initialize motor control state
*
**********************************************/
void IniMCTRLSTATE(void){
	focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;
}

/**********************************************
* Function Name :	InitMCTRLFLAG2
* Description :		Initialize motor control flag2
*
**********************************************/
void InitMCTRLFLAG2(void){
	focdataindex2.mCtrlp1.mCtrlflag2.all = 0;
}

/**********************************************
* Function Name :	InitMCTRLErrorFlag
* Description :		Initialize motor control error flag
*
**********************************************/
void InitMCTRLErrorFlag(void){
	focdataindex2.mCtrlp1.mCtrl_Error_flag.all = 0;
	focdataindex2.mCtrlp1.mCtrl_Error_flag2.all = 0;
}

/**********************************************
* Function Name :	InitElecTheta
* Description :		Initialize foc electrical theta
*
**********************************************/
void InitElecTheta(void){
	focdataindex2.mCtrlp1.EstTheta = 0;
	focdataindex2.mCtrlp1.Theta = 0;
	focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta = 0;
	focdataindex2.mCtrlp1.sincoscalc_para.SINValue = 0;
	focdataindex2.mCtrlp1.sincoscalc_para.COSValue = 0;
}

/**********************************************
* Function Name :	InitVoltageControlRef
* Description :		Initialize voltage control reference
*
**********************************************/
void InitVoltageControlRef(void){
	focdataindex2.mCtrlp1.Vq_Ref = _IQ(0.0);
	focdataindex2.mCtrlp1.Vd_Ref = _IQ(0.0);
}

/**********************************************
* Function Name :	InitCurrentControlRef
* Description :		Initialize current control reference
*
**********************************************/
void InitCurrentControlRef(void){
	focdataindex2.mCtrlp1.Iq_Ref = 0;
	focdataindex2.mCtrlp1.Id_Ref = 0;
}

/**********************************************
* Function Name :	InitSpeedControlRef
* Description :		Initialize speed control reference
*
**********************************************/
void InitSpeedControlRef(void){
	focdataindex2.mCtrlp1.current_control_tick_cnt = 0;
	focdataindex2.mCtrlp1.Spd_Ref = 0;
}

/**********************************************
* Function Name :	InitSLESSCTRL
* Description :		Initialize sensorless control flow
*
**********************************************/
void InitSLESSCTRL(void){
	focdataindex2.mCtrlp1.sless_state = PhaseLack_Check_Delay;
	focdataindex2.mCtrlp1.sless_cnt = 0;
	focdataindex2.mCtrlp1.sless_cnt1 = 0;
	focdataindex2.mCtrlp1.StartupDelayCnt = 0;
	focdataindex2.mCtrlp1.IDQZERO_cnt = 0;
	focdataindex2.mCtrlp1.sless_dirchg_mbrake_cnt = 0;
	focdataindex2.mCtrlp1.OverSpeedCnt = 0;
	focdataindex2.mCtrlp1.Reverse1 = 0;
	//focdataindex2.mCtrlp1.Reverse3 = 0;
	focdataindex2.mCtrlp1.Last_SPDCMD = 0;
	focdataindex2.mCtrlp1.Last_IQCMD = 0;
	focdataindex2.mCtrlp1.SVPWM_Mode_temp = 0;
	focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
	focdataindex2.mCtrlp1.on_fly_max_spd = 0;
	focdataindex2.mCtrlp1.pwm_free_state = PWM_FREE_NON;
}

/**********************************************
* Function Name :	InitPWMOutput
* Description :		Initialize PWM output buffer
*
**********************************************/
void InitPWMOutput(void){
	focdataindex2.mCtrlp1.PWM_OUTA = 0;
	focdataindex2.mCtrlp1.PWM_OUTB = 0;
	focdataindex2.mCtrlp1.PWM_OUTC = 0;
	focdataindex2.mCtrlp1.PWM_OUTAACR = 0;
	focdataindex2.mCtrlp1.PWM_OUTACCR = 0;
	focdataindex2.mCtrlp1.PWM_OUTBACR = 0;
	focdataindex2.mCtrlp1.PWM_OUTBCCR = 0;
	focdataindex2.mCtrlp1.PWM_OUTCACR = 0;
	focdataindex2.mCtrlp1.PWM_OUTCCCR = 0;
}

/**********************************************
* Function Name :	InitCurCalibration
* Description :		Initialize current calibration
*
**********************************************/
void InitCurCalibration(void)
{
	focdataindex2.mCtrlp1.IABUF = 0;
	focdataindex2.mCtrlp1.IBBUF = 0;
	focdataindex2.mCtrlp1.IACalBUF = 0;
	focdataindex2.mCtrlp1.IBCalBUF = 0;
	focdataindex2.mCtrlp1.ADCSampleCnt = 0;	
}

/**********************************************
* Function Name :	InitThetaComp
* Description :		Initialize electrical theta compensation parameter
*
**********************************************/
void InitThetaComp(void)
{
	focdataindex2.mCtrlp1.ThetaCompPara.RealSpd = 0;
	focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp = 0;
	focdataindex2.mCtrlp1.RealThetaComp = 0;
}

/**********************************************
* Function Name :	InitSystemInfo
* Description :		Initialize motor control system
*
**********************************************/
void InitSystemInfo(void)
{
	focdataindex2.mCtrlp1.DC_Link_Voltage = 0;
	focdataindex2.mCtrlp1.DC_Link_Current = 0;
	focdataindex2.mCtrlp1.HeatsinkTemp = 0;
	focdataindex2.mCtrlp1.restart_waiting_cnt = 0;
	focdataindex2.mCtrlp1.BlockRotorCnt = 0;
	focdataindex2.mCtrlp1.IDC_Value = 0;
	focdataindex2.mCtrlp1.system_cnt = 0;
	focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_NON;
}

/**********************************************
* Function Name :	InitIPD
* Description :		Initialize initial position detection
*
**********************************************/
void InitIPD(void)
{
	unsigned char i = 0;
	for(i=0;i<=7;i++){
		focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[i] = 0;
	}
	focdataindex2.mCtrlp1.IPDpara.IPDTheta = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDIdref = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDtheta_change_cnt = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDRealId = 0;
	focdataindex2.mCtrlp1.IPDpara.idmaxvalue = 0;
	focdataindex2.mCtrlp1.IPDpara.idmaxvalue2 = 0;
	focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_INIT;
	focdataindex2.mCtrlp1.IPDpara.ipdphasenumber = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index_temp = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index_temp2 = 0;
	//focdataindex2.mCtrlp1.IPDpara.reverse1 = 0;
	focdataindex2.mCtrlp1.IPDpara.IPD_Time_CAP_Flag = 0;
	focdataindex2.mCtrlp1.IPDpara.IPD_Time_Out_Flag = 0;
	focdataindex2.mCtrlp1.IPDpara.reverse2 = 0;
}

/**********************************************
* Function Name :	InitDBComp
* Description :		Initialize deadband comp variable
*
**********************************************/
void InitDBComp(void){
	focdataindex18.dbcomp_para.dbc_sin_cos.COSValue = 0;
	focdataindex18.dbcomp_para.dbc_sin_cos.SINValue = 0;
	focdataindex18.dbcomp_para.dbc_sin_cos.ElecTheta = 0;
	focdataindex18.dbcomp_para.dbc_elec_theta = 0;
	focdataindex18.dbcomp_para.dbc_ipark_cos = 0;
	focdataindex18.dbcomp_para.dbc_ipark_sin = 0;
	focdataindex18.dbcomp_para.dbc_id = 0;
	focdataindex18.dbcomp_para.dbc_iq = 0;
	focdataindex18.dbcomp_para.dbc_spdfbk = 0;
	focdataindex18.dbcomp_para.dbc_id_filter = 0;
	focdataindex18.dbcomp_para.dbc_iq_filter  = 0;
	focdataindex18.dbcomp_para.dbc_ialpha  = 0;
	focdataindex18.dbcomp_para.dbc_ibeta  = 0;
	focdataindex18.dbcomp_para.dbc_ia  = 0;
	focdataindex18.dbcomp_para.dbc_ib  = 0;
	focdataindex18.dbcomp_para.dbc_ic  = 0;
	focdataindex18.dbcomp_para.dbc_theta_tmp  = 0;
	focdataindex18.dbcomp_para.dbc_vd_comp  = 0;
	focdataindex18.dbcomp_para.dbc_vq_comp  = 0;
	focdataindex18.dbcomp_para.dbc_code  = 0;
	focdataindex18.dbcomp_para.dbc_verr = 0;
}

/**********************************************
* Function Name :	InitDecouple
* Description :		Initialize current loop decouple variable
*
**********************************************/
void InitDecouple(void){
	focdataindex19.decp_para.wr_lq_iq = 0;
	focdataindex19.decp_para.wr_ld_id = 0;
	focdataindex19.decp_para.wr_lamda = 0;
	focdataindex19.decp_para.decp_wr = 0;
	focdataindex19.decp_para.decp_iq = 0;
	focdataindex19.decp_para.decp_id = 0;
}

/**********************************************
* Function Name :	InitActiveBrake
* Description :		Initialize active brake variable
*
**********************************************/
void InitActiveBrake(void){
	focdataindex2.mCtrlp1.actbrake_curloop_cnt = 0;
	focdataindex2.mCtrlp1.actbrake_cur = 0;
}

/**********************************************
* Function Name :	InitMCTRLFLAG4
* Description :		Initialize motor control flag2
*
**********************************************/
void InitSYSCTRLFLAG(void){
	focdataindex2.mCtrlp1.sysflag.all = 0;
}

/**********************************************
* Function Name :	InitPOWLIM
* Description :		Initialize power limit variable
*
**********************************************/
void InitPOWLIM(void){
	focdataindex2.mCtrlp1.pow_lim_vol_fbk = 0;
}

/**********************************************
* Function Name :	InitADDataBUF
* Description :		Initialize ADC data buffer
*
**********************************************/
void InitADDataBUF(void){
	u8 i;
	for(i = 0;i <= 7; i++){
		focdataindex2.mCtrlp1.ADC0_DR[i] = 0;
	}	
}

/**********************************************
* Function Name :	InitSVSECBUF
* Description :		Initialize SVPWM sector buffer
*
**********************************************/
void InitSVSECBUF(void){
	focdataindex2.mCtrlp1.svsec[0] = 0;
	focdataindex2.mCtrlp1.svsec[1] = 0;
}

/**********************************************
* Function Name :	InitBEMFDET
* Description :		Initialize Back-emf detection 
*
**********************************************/
void InitBEMFDET(void){
	focdataindex2.mCtrlp1.Phase_A_vol = 0;
	focdataindex2.mCtrlp1.Phase_B_vol = 0;
	focdataindex2.mCtrlp1.Phase_C_vol = 0;
	focdataindex2.mCtrlp1.Bemf_AB = 0;
	focdataindex2.mCtrlp1.Bemf_BC = 0;
	focdataindex2.mCtrlp1.Bemf_CA = 0;
	focdataindex2.mCtrlp1.bemf_clark.Ia = 0;
	focdataindex2.mCtrlp1.bemf_clark.Ib = 0;
	focdataindex2.mCtrlp1.bemf_clark.Ic = 0;
	focdataindex2.mCtrlp1.bemf_clark.Ialpha = 0;
	focdataindex2.mCtrlp1.bemf_clark.Ibeta = 0;
}

/**********************************************
* Function Name :	InitFW
* Description :		Initialize flux weakening variable 
*
**********************************************/
void InitFW(void){
	focdataindex21.fw_para.pid_para.Ref = 0;
	focdataindex21.fw_para.pid_para.Fdb = 0;
	focdataindex21.fw_para.pid_para.Err = 0;
  focdataindex21.fw_para.pid_para.Up = 0;
  focdataindex21.fw_para.pid_para.Ui = 0;
  focdataindex21.fw_para.pid_para.Ud = 0;
  focdataindex21.fw_para.pid_para.OutPresat = 0;
  focdataindex21.fw_para.pid_para.Out = 0;
  focdataindex21.fw_para.pid_para.SatErr = 0;
  focdataindex21.fw_para.pid_para.Up1 = 0;
	focdataindex21.fw_para.pid_para.Kd = 0;
	focdataindex21.fw_para.pid_para.Kc = 0;
	focdataindex21.fw_para.Vs_Fdb = 0;
	focdataindex21.fw_para.Vs_Fdb_FOUT = 0;
	focdataindex21.fw_para.Id_ref = 0;
	focdataindex21.fw_para.Iq_ref = 0;
}

/**********************************************
* Function Name :	InitDCRipple_Supress
* Description :	Initialize DC ripple supression variable 
*
**********************************************/
void InitDCRipple_Supress(void){
	focdataindex2.mCtrlp1.vd_sum_base = 0;
	focdataindex2.mCtrlp1.vq_sum_base = 0;
}

/**********************************************
* Function Name :	InitNFO
* Description :	Initialize NFO variable 
*
**********************************************/
void Init_NFO(void){
	focdataindex22.nfo_para.state_x1_old = 0;
	focdataindex22.nfo_para.state_x2_old = 0;
	focdataindex22.nfo_para.state_x1 = 0;
	focdataindex22.nfo_para.state_x2 = 0;
	focdataindex22.nfo_para.lamda_alpha = 0;
	focdataindex22.nfo_para.lamda_beta = 0;
	focdataindex22.nfo_para.EstTheta = 0;
}

/**********************************************
* Function Name :	CurrentSampleAutoCal
* Description :		Auto calibration of the zero offset current
*
**********************************************/
u8 CurrentSampleAutoCal(u16 CurA, u16 CurB)
{
	focdataindex2.mCtrlp1.IACalBUF += CurA;
	focdataindex2.mCtrlp1.IBCalBUF += CurB; 									
	if(++focdataindex2.mCtrlp1.ADCSampleCnt == 16){
		focdataindex2.mCtrlp1.ADCSampleCnt = 0;
		focdataindex2.mCtrlp1.IACalBUF = focdataindex2.mCtrlp1.IACalBUF >> 4;
		focdataindex2.mCtrlp1.IBCalBUF = focdataindex2.mCtrlp1.IBCalBUF >> 4;				
		return 1;
	}
	else{
	 return 0;
	}
}

/**********************************************
* Function Name :	InitFOCLib
* Description :		Initialize foc library
*
**********************************************/
void InitFOCLib(void)
{
	//SVPWM
	InitSVPWM();
		
	//Inverse Park
	InitINVPARK();
	
	//Clark 
	InitCLARK();
	
	//Park
	InitPARK();

	//INVPARK LIMIT
	InitINVPARKLIM();
	
	//Current Sample
	InitCurSample();

	//Current PID_id
	InitIdPID();

	//Current PID_iq
	InitIqPID();
			
	//Speed Control PID
	InitHALL_SPDPID();
	
	//Sensorless Speed Control PID
	InitSLESS_SPDPID();
	
	//Sensorless Position Estimaor(SMC)
	InitSMOPara();
	
	//Real Position Observer
	InitRPOPara();
	
	//IF Startup
	InitIFStart();
	
	//Sensorless Alignment
	InitAlignmentPara();
	
	//Hall Based Control
#if HALL_CTRL
	InitHallPara();
#endif
	
	//Elec. Theta
	InitElecTheta();
	
	//Init. Voltage Control
	InitVoltageControlRef();

	//Current Control Reference
	InitCurrentControlRef();

	//Speed Control Reference
	InitSpeedControlRef();
	
	//Sensorless Control
	InitSLESSCTRL();
	
	//PWM Output
	InitPWMOutput();
	
	//Init Motor Control Error Flag
	InitMCTRLErrorFlag();
	
	//Init Current Offset Calibration
	InitCurCalibration();
	
	//Init Motor Control Flag2
	InitMCTRLFLAG2();
	
	//Init Theta Compensation
	InitThetaComp();
	
	//Init IPD
	InitIPD();
	
	//Init System Information
	InitSystemInfo();
	
	//Init deadband comp variable
	InitDBComp();
	
	//Init decouple variable
	InitDecouple();
	
	//Init active brake
	InitActiveBrake();
	
	//Init sensorless connect to closed-loop related parameters
	InitCON2CLOPara();
	
	//Init System Control Flag
	InitSYSCTRLFLAG();
	
	//Init Power limit
	InitPOWLIM();
	
	//Init ADC data buffer
	InitADDataBUF();
	
	//Init SVPWM sector data buffer
	InitSVSECBUF();
	
	//Back-emf detection
	InitBEMFDET();
	
	//Flux weakening
	InitFW();
	
	//DC ripple supression
	InitDCRipple_Supress();
	
	//Nonlinear Flux Observer
	Init_NFO();
}

/**********************************************
* Function Name :	SysInit
* Description :		Initialize foc library in MotorControlStateMachine function
*
**********************************************/
void SysInit(void)
{
	//SVPWM
	InitSVPWM();
		
	//Inverse Park
	InitINVPARK();
	
	//Clark 
	InitCLARK();
	
	//Park
	InitPARK();

	//INVPARK LIMIT
	InitINVPARKLIM();
	
	//Current Sample
	InitCurSample();

	//Current PID_id
	InitIdPID();

	//Current PID_iq
	InitIqPID();
			
	//Speed Control PID
	InitHALL_SPDPID();
	
	//Sensorless Speed Control PID
	InitSLESS_SPDPID();
	
	//Sensorless Position Estimaor(SMC)
	InitSMOPara();
	
	//Real Position Observer
	InitRPOPara();
	
	//IF Startup
	InitIFStart();
	
	//Sensorless Alignment
	InitAlignmentPara();
		
	//Elec. Theta
	InitElecTheta();
	
	//Init. Voltage Control
	InitVoltageControlRef();

	//Current Control Reference
	InitCurrentControlRef();

	//Speed Control Reference
	InitSpeedControlRef();
	
	//Sensorless Control
	InitSLESSCTRL();
	
	//PWM Output
	InitPWMOutput();
	
	//Init Motor Control Error Flag
	InitMCTRLErrorFlag();
	
	//Init Current Offset Calibration
	InitCurCalibration();
	
	//Init Motor Control Flag2
	InitMCTRLFLAG2();
		
	//Init Theta Compensation
	InitThetaComp();
	
	//Init IPD
	InitIPD();
	
	//Init System Information
	InitSystemInfo();
	
	//Init deadband comp variable
	InitDBComp();
	
	//Init decouple variable
	InitDecouple();
	
	//Init active brake
	InitActiveBrake();
	
	//Init sensorless connect to closed-loop related parameters
	InitCON2CLOPara();
	
	//Init System Control Flag
	InitSYSCTRLFLAG();
	
	//Init Power limit
	InitPOWLIM();
	
	//Init ADC high priority data buffer
	InitADDataBUF();
	
	//Init SVPWM sector data buffer
	InitSVSECBUF();
	
	//Back-emf detection
	InitBEMFDET();
	
	//Flux weakening
	InitFW();
	
	//DC ripple supression
	InitDCRipple_Supress();
	
	//Nonlinear Flux Observer
	Init_NFO();
}

/**********************************************
* Function Name :	Ramp_Controller
* Description :		Ramp command generator
*
**********************************************/
#pragma arm section code = "RAMP_CODE"
s16 Ramp_Controller(s32 CMD, s32 Ref, s32 RisingStep, s32 FallingStep)
{
	if(Ref >= 0){
		if( Ref < CMD){
			Ref += RisingStep;
			if(Ref > CMD){
				Ref = CMD;
			}
		}
		else if(Ref > CMD){
			Ref -= FallingStep;
			if(Ref < CMD){
				Ref = CMD;
			}
		}
	}
	else{
		if( Ref < CMD){
			Ref += FallingStep;
			if(Ref > CMD){
				Ref = CMD;
			}
		}
		else if(Ref > CMD){
			Ref -= RisingStep;
			if(Ref < CMD){
				Ref = CMD;
			}
		}
	}
	return (s16)Ref;
}
#pragma arm section code
#ifdef SLESS_CTRL
/**********************************************
* Function Name : SLESS_ClosedLoop_InitCur
* Description :	Set the initial current before entering closed loop state in sensorless control
*
**********************************************/
void SLESS_ClosedLoop_InitCur(void)
{
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){
		focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.Iq_Ref;
	}
	else{
#if (PID_REZ == PID_REZ_Q13)	
		focdataindex10.pidslessspd1.Ui = (focdataindex2.mCtrlp1.Iq_Ref >> QSHIFT);
#else
		focdataindex10.pidslessspd1.Ui = (focdataindex2.mCtrlp1.Iq_Ref);
#endif
	}
}

/**********************************************
* Function Name :	PhaseLack_Check_Delay_FUNC
* Description: Phase Lack Check Delay
**********************************************/
void PhaseLack_Check_Delay_FUNC(void){
	focdataindex2.mCtrlp1.protflag.bits.LackPhaseErrorEN = PHASELACK_CHECK_SW;
	if(focdataindex2.mCtrlp1.protflag.bits.LackPhaseErrorEN){
		focdataindex2.mCtrlp1.EstTheta = DEGREE_Q16(240.0);
		if(++focdataindex2.mCtrlp1.sless_cnt>50){
#ifdef ONE_SHUNT_FOC
			pu.PwmReturn(&pu);
#endif
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_state = PhaseLack_Check;
		}
	}
	else{
		focdataindex2.mCtrlp1.EstTheta = DEGREE_Q16(0.0);
		focdataindex2.mCtrlp1.sless_state = SLESSIdle;
	}
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}


/**********************************************
* Function Name :	PhaseLack_Check_FUNC
* Description: Phase Lack Check
* Related Parameters in UserPara.h:
1. FOC Ticks per Pulsed Current: FOC_TICKS_PER_PHASELACK_CHECK_HIGHPULSE
2. Currrent Threshold of Non Phase Lack: PHASELACK_CHECK_LEVEL_A
3. FOC Ticks per Feedback Currrent Over Threshold: FOC_TICKS_PER_PHASELACK_CHECK_OVERCUR
4. Pulsed Current Value: PHASELACK_CHECK_CUR_A  
* Note:
1. FOC_TICKS_PER_PHASELACK_CHECK_HIGHPULSE must be greater than FOC_TICKS_PER_PHASELACK_CHECK_OVERCUR
**********************************************/
void PhaseLack_Check_FUNC(void){
	focdataindex2.mCtrlp1.sless_cnt++;
	if(focdataindex2.mCtrlp1.sless_cnt <= focdataindex2.mCtrlp1.PhaseLack_check_highpulse_cnt){
		focdataindex2.mCtrlp1.EstTheta = DEGREE_Q16(240.0);
		if(((_IQabs(focdataindex6.clark1.Ia)) >= focdataindex2.mCtrlp1.PhaseLack_check_CURlevel) && ((_IQabs(focdataindex6.clark1.Ib))>= focdataindex2.mCtrlp1.PhaseLack_check_CURlevel)\
			&& ((_IQabs(focdataindex6.clark1.Ic)) >= focdataindex2.mCtrlp1.PhaseLack_check_CURlevel)){
			focdataindex2.mCtrlp1.sless_cnt1++;
		}
	}
	else if(focdataindex2.mCtrlp1.sless_cnt <= (focdataindex2.mCtrlp1.PhaseLack_check_highpulse_cnt + focdataindex2.mCtrlp1.PhaseLack_check_lowpulse_cnt)){
		PwmFreeRun(&pu);
		InitIdPID();
		InitIqPID();
		focdataindex2.mCtrlp1.Vd_Ref = 0;
		focdataindex2.mCtrlp1.Vq_Ref = 0;
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
	}
	else{
		if(focdataindex2.mCtrlp1.sless_cnt1 >= focdataindex2.mCtrlp1.PhaseLack_check_OverCURlevel_cnt){
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
			focdataindex2.mCtrlp1.sless_cnt = 0;
#ifdef ONE_SHUNT_FOC
#else
			pu.PwmReturn(&pu);
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
#endif
			focdataindex2.mCtrlp1.sless_state = SLESSIdle;
		}
		else{
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
			focdataindex2.mCtrlp1.sless_state = PhaseLack_Check_error;
			PwmFreeRun(&pu);
		}
	}
	
	//Assign Id, Iq ref
	if(focdataindex2.mCtrlp1.sless_cnt <= focdataindex2.mCtrlp1.PhaseLack_check_highpulse_cnt){
		focdataindex2.mCtrlp1.Id_Ref = focdataindex2.mCtrlp1.PhaseLack_check_CURCommand;
		focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
	}
	else{
		focdataindex2.mCtrlp1.Id_Ref = 0;
		focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
	}
}

/**********************************************
* Function Name :	SLESSIdle_FUNC
* Related Parameters in UserPara.h:
* Under speed level => SENSORLESS_SYNSPD_L_PCT
**********************************************/
void SLESSIdle_FUNC(void){
#ifdef ONE_SHUNT_FOC	
	//Turn off all switches
	focdataindex2.mCtrlp1.Vd_Ref = 0;
	focdataindex2.mCtrlp1.Vq_Ref = 0;
	focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
	PwmFreeRun(&pu);
#else
	focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
#endif
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){				
		if((_IQabs(focdataindex2.mCtrlp1.Spd_CMD)) >= focdataindex2.mCtrlp1.SynSpd_L){//Abs(Speed command) > Under speed level
			focdataindex2.mCtrlp1.sless_state = SLESSInit;
		}
	}
	else{					
		if(focdataindex2.mCtrlp1.IQ_CMD != 0){//Current command !=0
			focdataindex2.mCtrlp1.sless_state = SLESSInit;
		}
	}
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}

/**********************************************
* Function Name :	SLESSInitFUNC
*
**********************************************/
void SLESSInitFUNC(void){
	InitIdPID();
	InitIqPID();
	InitSLESS_SPDPID();
	InitIFStart();
	InitAlignmentPara();
	InitVoltageControlRef();
	InitSpeedControlRef();
	InitThetaComp();
	InitIPD();
	InitDBComp();
	InitSLESSCTRL();
	InitActiveBrake();
	InitCON2CLOPara();
	InitRPOPara();
	
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){//Speed Control	
		if(focdataindex2.mCtrlp1.Spd_CMD>0){
			focdataindex12.posest_smc1.MOTOR_DIR = 0;
			focdataindex20.rpo_para.MOTOR_DIR = 0;
		}
		else if(focdataindex2.mCtrlp1.Spd_CMD<0){
			focdataindex12.posest_smc1.MOTOR_DIR = 1;
			focdataindex20.rpo_para.MOTOR_DIR = 1;
		}
	}
	else{//Torque Control
		if(focdataindex2.mCtrlp1.IQ_CMD>0){
			focdataindex12.posest_smc1.MOTOR_DIR = 0;
			focdataindex20.rpo_para.MOTOR_DIR = 0;
		}
		else if(focdataindex2.mCtrlp1.IQ_CMD<0){
			focdataindex12.posest_smc1.MOTOR_DIR = 1;
			focdataindex20.rpo_para.MOTOR_DIR = 1;
		}
	}
	focdataindex2.mCtrlp1.sless_state = SpdDet;
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}

/**********************************************
BEMF_SPD_CALC
**********************************************/
void BEMF_SPD_CALC(void){
	//ealpha ebeta calculation
	focdataindex2.mCtrlp1.Bemf_AB = focdataindex2.mCtrlp1.Phase_A_vol - focdataindex2.mCtrlp1.Phase_B_vol; 
	focdataindex2.mCtrlp1.Bemf_BC = focdataindex2.mCtrlp1.Phase_B_vol - focdataindex2.mCtrlp1.Phase_C_vol; 
	focdataindex2.mCtrlp1.Bemf_CA = focdataindex2.mCtrlp1.Phase_C_vol - focdataindex2.mCtrlp1.Phase_A_vol; 
	focdataindex2.mCtrlp1.bemf_clark.Ia = focdataindex2.mCtrlp1.Bemf_AB;
	focdataindex2.mCtrlp1.bemf_clark.Ib = focdataindex2.mCtrlp1.Bemf_BC;
	focdataindex2.mCtrlp1.bemf_clark.Ic = focdataindex2.mCtrlp1.Bemf_CA;
	Clark(&focdataindex2.mCtrlp1.bemf_clark);
	
	//Electrical theta & speed calculation
	focdataindex20.rpo_para.EstIalpha = focdataindex2.mCtrlp1.bemf_clark.Ialpha;
	focdataindex20.rpo_para.EstIbeta =  focdataindex2.mCtrlp1.bemf_clark.Ibeta;
	RPObserver(&focdataindex20.rpo_para);
}

/**********************************************
* Function Name: SpdDetFUNC
* Description: Detect whether Motor Speed greater than On Fly Speed Threshold 
* Related Parameters in UserPara.h:
1. On Fly Detection Enable: ONFLY_CTLR_EN
2. On Fly Speed Threshold: ONFLY_SPD_THR_RPM 
3. Motor Speed over On Fly Speed Threshold Time: OVER_ONFLY_SPD_THR_TIME_MSEC
4. On Fly Detection Time: ONFLY_SPD_DET_TIME_MSEC
5. Active Brake Enable: ACTIVE_BRAKE_EN
* Note: ONFLY_SPD_DET_TIME_MSEC must be greater than OVER_ONFLY_SPD_THR_TIME_MSEC
**********************************************/
void SpdDetFUNC(void)
{
#if (ONFLY_CTLR_EN == 1)
	s16 Spd_fbk_tmp = 0;
#ifdef ONE_SHUNT_FOC	
	if(focdataindex12.posest_smc1.MOTOR_DIR == 0){
		Spd_fbk_tmp = focdataindex20.rpo_para.Spd_fbk; 
	}
	else if(focdataindex12.posest_smc1.MOTOR_DIR == 1){
		Spd_fbk_tmp = -focdataindex20.rpo_para.Spd_fbk;
	}
#else
	if(focdataindex12.posest_smc1.MOTOR_DIR == 0){
		Spd_fbk_tmp = focdataindex12.posest_smc1.Spd_fbk; 
	}
	else if(focdataindex12.posest_smc1.MOTOR_DIR == 1){
		Spd_fbk_tmp = -focdataindex12.posest_smc1.Spd_fbk;
	}
#endif

	if(Spd_fbk_tmp >= (focdataindex2.mCtrlp1.SynSpd_H)){//(Motor speed > on-fly speed) and (Expected motor rotated direction)   
		if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.high_spddet_cnt_limit){
			focdataindex2.mCtrlp1.sless_cnt = focdataindex2.mCtrlp1.high_spddet_cnt_limit + 1;
			if(Spd_fbk_tmp <= (_IQ(ON_FLY_STARTUP_MAX_SPEED_RPM/Motor_Rated_Speed))){
				focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
				focdataindex2.mCtrlp1.sless_cnt = 0;
				focdataindex2.mCtrlp1.sless_cnt1 = 0;				
#ifdef ONE_SHUNT_FOC				
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_RUN;
#endif
				focdataindex2.mCtrlp1.sless_state = ONFLY_SPD_CHK;
			}	
		}		
	}
	else if(Spd_fbk_tmp <= (-focdataindex2.mCtrlp1.SynSpd_H)){//(Motor speed > on-fly speed) and (unxpected motor rotated direction)  
		if(++focdataindex2.mCtrlp1.sless_cnt1 > focdataindex2.mCtrlp1.high_spddet_cnt_limit){
			focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
			if(focdataindex2.mCtrlp1.Active_BRK_EN){//Active brake enabled	
#ifdef ONE_SHUNT_FOC		
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_RUN;
#endif
				focdataindex2.mCtrlp1.sless_state = Active_Brake;
			}
			else{//Active brake disabled
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
				focdataindex2.mCtrlp1.Vd_Ref = 0;
				focdataindex2.mCtrlp1.Vq_Ref = 0;	
#ifdef ONE_SHUNT_FOC		
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
#else
				focdataindex2.mCtrlp1.SVPWM_Mode_temp = focdataindex4.svpwm1.Mode;
				focdataindex4.svpwm1.Mode = SVPWM5;
#endif
				focdataindex2.mCtrlp1.sless_state = BEMF_Brake;				
			}
		} 
	}
	else{
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_cnt1 = 0;
		if(++focdataindex2.mCtrlp1.sless_mbrake_cnt > focdataindex2.mCtrlp1.onfly_spd_det_time){//Time over on fly speed detective time
			focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			focdataindex2.mCtrlp1.Vq_Ref = 0;	
#ifdef ONE_SHUNT_FOC		
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
#else
			focdataindex2.mCtrlp1.SVPWM_Mode_temp = focdataindex4.svpwm1.Mode;
			focdataindex4.svpwm1.Mode = SVPWM5;
#endif
			focdataindex2.mCtrlp1.sless_state = BEMF_Brake;
		}
	}
#else
	focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
	focdataindex2.mCtrlp1.Vd_Ref = 0;
	focdataindex2.mCtrlp1.Vq_Ref = 0;	
#ifdef ONE_SHUNT_FOC		
	focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
#else
	focdataindex2.mCtrlp1.SVPWM_Mode_temp = focdataindex4.svpwm1.Mode;
	focdataindex4.svpwm1.Mode = SVPWM5;
#endif
	focdataindex2.mCtrlp1.sless_state = BEMF_Brake;
#endif

	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}


/**********************************************
* Function Name :	ONFLY_SPD_CHK_FUNC
* Description: Get the Convergence Value of SMO Speed Information 
**********************************************/
void ONFLY_SPD_CHK_FUNC(void){
	s16 spd_fbk_temp;
	if(focdataindex12.posest_smc1.MOTOR_DIR == 1){
		spd_fbk_temp = (-focdataindex2.mCtrlp1.Spd_Fbk);
	}
	else{
		spd_fbk_temp = focdataindex2.mCtrlp1.Spd_Fbk;
	}
	
	if(spd_fbk_temp > focdataindex2.mCtrlp1.on_fly_max_spd){
		focdataindex2.mCtrlp1.on_fly_max_spd = spd_fbk_temp;
		focdataindex2.mCtrlp1.sless_cnt = 0;
	}
	else{
		focdataindex2.mCtrlp1.sless_cnt++;
		if(++focdataindex2.mCtrlp1.sless_cnt > (Speed_Execution_Rate * 20)){
			focdataindex2.mCtrlp1.sless_cnt = 0;
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){
				focdataindex2.mCtrlp1.Spd_Ref = focdataindex2.mCtrlp1.Spd_Fbk;
			}
			focdataindex2.mCtrlp1.sless_state = CLOSED_LOOP;
		}
	}
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}

/**********************************************
* Function Name :	BEMF_Brake_FUNC
* Description: Motor Standstill Detection on Bemf Brake condition
* Related Parameters in UserPara.h:
1. Motor Standstill Time: STARTUPSPD_DET_TIME_MSEC
2. Bemf_Brake Time Out: BEMF_BRAKE_TIME_OUT_MSEC
**********************************************/
void BEMF_Brake_FUNC(void){	
	//Detect whether motor speed closed to 0
	//ealpha ebeta calculation
#ifdef ONE_SHUNT_FOC	
	if(++focdataindex2.mCtrlp1.sless_cnt >= CYCLE_BEMF_BRAKE_TIME){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_state = CYCLE_BEMF_BRAKE_RELEASE;
		IO_FREE();
	}
#else
	focdataindex2.mCtrlp1.Bemf_AB = focdataindex6.clark1.Ia - focdataindex6.clark1.Ib;
	focdataindex2.mCtrlp1.Bemf_BC = focdataindex6.clark1.Ib - focdataindex6.clark1.Ic;
	focdataindex2.mCtrlp1.Bemf_CA = focdataindex6.clark1.Ic - focdataindex6.clark1.Ia;
	if((_IQabs(focdataindex2.mCtrlp1.Bemf_AB) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr) && (_IQabs(focdataindex2.mCtrlp1.Bemf_BC) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr) && (_IQabs(focdataindex2.mCtrlp1.Bemf_CA) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr)){
		++focdataindex2.mCtrlp1.sless_cnt1;
	}
#endif	
	
	if(focdataindex2.mCtrlp1.sless_cnt1 > focdataindex2.mCtrlp1.startupspd_det_time){//Time > Motor Standstill Time
		focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
		focdataindex2.mCtrlp1.sless_cnt1 = 0;
		focdataindex2.mCtrlp1.sless_cnt = 0;
#ifdef ONE_SHUNT_FOC
		focdataindex2.mCtrlp1.sless_state = PWM_FREE;
		focdataindex2.mCtrlp1.pwm_free_state = PWM_FREE_STARTUP_DELAY;
		IO_FREE();
#else
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		InitIdPID();
		InitIqPID();
		focdataindex4.svpwm1.Mode = focdataindex2.mCtrlp1.SVPWM_Mode_temp;
		focdataindex2.mCtrlp1.sless_state = StartupDelay;
#endif
	}
	//Detect whether motor speed closed to 0 END
	
	if(++focdataindex2.mCtrlp1.sless_mbrake_cnt > focdataindex2.mCtrlp1.bemf_brake_limited_time){//Bemf Brake Time Out
		focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
		focdataindex2.mCtrlp1.sless_cnt1 = 0;
		focdataindex2.mCtrlp1.sless_cnt = 0;
#ifdef ONE_SHUNT_FOC
		focdataindex2.mCtrlp1.sless_state = PWM_FREE;
		focdataindex2.mCtrlp1.pwm_free_state = PWM_FREE_BRAKE_ERR;
		IO_FREE();
#else
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		InitIdPID();
		InitIqPID();
		focdataindex4.svpwm1.Mode = focdataindex2.mCtrlp1.SVPWM_Mode_temp;
		focdataindex2.mCtrlp1.sless_state = Brake_error;
		pu.PwmFree(&pu);
#endif
	}
	
	if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Command Direction is changed
		focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;	
		focdataindex2.mCtrlp1.sless_mbrake_cnt = 0;
		focdataindex2.mCtrlp1.sless_cnt1 = 0;
		focdataindex2.mCtrlp1.sless_cnt  = 0;
#ifdef ONE_SHUNT_FOC
		focdataindex2.mCtrlp1.sless_state = PWM_FREE;
		focdataindex2.mCtrlp1.pwm_free_state = PWM_FREE_IDLE;
		IO_FREE();
#else
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		InitIdPID();
		InitIqPID();
		focdataindex4.svpwm1.Mode = focdataindex2.mCtrlp1.SVPWM_Mode_temp;
		focdataindex2.mCtrlp1.sless_state = SLESSIdle;	
#endif
	}
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}

/**********************************************
* Function Name :	BEMF_Brake_FUNC2
* Description: Motor Standstill Detection on Bemf Brake condition
* Related Parameters in UserPara.h:
**********************************************/
void BEMF_Brake_FUNC2(void){
	if(++focdataindex2.mCtrlp1.sless_cnt>=CYCLE_BEMF_BRAKE_RELEASE_TIME){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_state = BEMF_Brake;
		focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
	}
	else{
		focdataindex2.mCtrlp1.Bemf_AB = focdataindex2.mCtrlp1.Phase_A_vol - focdataindex2.mCtrlp1.Phase_B_vol; 
		focdataindex2.mCtrlp1.Bemf_BC = focdataindex2.mCtrlp1.Phase_B_vol - focdataindex2.mCtrlp1.Phase_C_vol; 
		focdataindex2.mCtrlp1.Bemf_CA = focdataindex2.mCtrlp1.Phase_C_vol - focdataindex2.mCtrlp1.Phase_A_vol;
		if((_IQabs(focdataindex2.mCtrlp1.Bemf_AB) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr) && (_IQabs(focdataindex2.mCtrlp1.Bemf_BC) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr) && (_IQabs(focdataindex2.mCtrlp1.Bemf_CA) <= focdataindex2.mCtrlp1.Motor_Standstill_Bemf_Thr)){
			++focdataindex2.mCtrlp1.sless_cnt1;
		}
		else{
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
		}
	}
}

/**********************************************
* Function Name :	Active_Brake_FUNC
* Description: Detect whether Motor Speed is less than Active Brake Speed Threshold  
* Related Parameters in UserPara.h:
1. Active Brake Speed Threshold: ACTIVE_BRAKE_LOWER_SPD_RPM
2. Detection Time: ACTIVE_BRAKE_SPD_DET_TIME_MSEC
3. Time Out: ACTIVE_BRAKE_TIME_OUT_MSE
**********************************************/
void Active_Brake_FUNC(void){
	focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta + DEGREE_Q16(180.0);
	if((_IQabs(focdataindex12.posest_smc1.Spd_fbk)) < focdataindex2.mCtrlp1.active_brake_lowerlim_spd){//Active brake lower limit speed 
		if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.active_brake_spd_dettime){//Active brake lower limit speed detect time
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
#ifdef ONE_SHUNT_FOC		
			focdataindex2.mCtrlp1.sless_state = PWM_FREE;
			focdataindex2.mCtrlp1.pwm_free_state = PWM_FREE_BEMF_BRAKE;
			PwmFreeRun(&pu);
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			focdataindex2.mCtrlp1.Vq_Ref = 0;
#else
			focdataindex2.mCtrlp1.sless_state = BEMF_Brake;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			focdataindex2.mCtrlp1.Vq_Ref = 0;	
			focdataindex2.mCtrlp1.SVPWM_Mode_temp = focdataindex4.svpwm1.Mode;
			focdataindex4.svpwm1.Mode = SVPWM5;
#endif	
		}
	}
	
	
	if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){//Direction of command is changed
		if(focdataindex2.mCtrlp1.actbrake_cur == 0){
			focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG = 0;	
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_cnt1 = 0;
			focdataindex2.mCtrlp1.sless_state = CLOSED_LOOP;
		}
	}
	
	
	if(++focdataindex2.mCtrlp1.sless_cnt1 > focdataindex2.mCtrlp1.active_brake_timeout){//Time out
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_cnt1 = 0;
		PwmFreeRun(&pu);
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
		focdataindex2.mCtrlp1.Vd_Ref = 0;
		focdataindex2.mCtrlp1.Vq_Ref = 0;
		focdataindex2.mCtrlp1.sless_state = Brake_error;
	}
}

/**********************************************
* Function Name :	StartupDelay_FUNC
* Description: Startup Delay 
* Related Parameters in UserPara.h:
1. Start up delay time: SENSORLESS_STARTUP_DELAY_CNT_MSEC
2. IPD Enable: IPD_EN
3. IAling Enable: SLESS_IALIGN(If Disable: Use VAlign)
**********************************************/
void StartupDelay_FUNC(void){
	if(++focdataindex2.mCtrlp1.StartupDelayCnt>focdataindex2.mCtrlp1.StartupDelayCntLimit){//(Time> Start up delay time)	
		focdataindex2.mCtrlp1.StartupDelayCnt = 0;
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.IPD){//IPD enabled
			focdataindex2.mCtrlp1.sless_state = IPD;
#if (IPD_TIME_BASE==1)
#ifdef EVB_65232
			PwmFreeRun(&pu);
			focdataindex2.mCtrlp1.protflag.bits.OverCurrentErrorEN = 0;//DISABLE OCP mechanism
			HT_MCTM0->CHBRKCTR &= 0xFFFFFFFE; //BK0E = 0; 
			HT_CMP0->VALR = (u8)(((s32)(focdataindex2.mCtrlp1.IPDpara.IPDIdcur) * (s32)(127)) >>15)+(127);//IPD time base current threshold
			BFTM_IntConfig(HT_BFTM1,ENABLE);	
			InitIdPID();
			InitIqPID();
			focdataindex2.mCtrlp1.Id_Ref = 0;
			focdataindex2.mCtrlp1.Iq_Ref = 0;
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			focdataindex2.mCtrlp1.Vq_Ref = 0;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
#endif
#endif
		}
		else{//IPD disabled		
			focdataindex2.mCtrlp1.sless_state = Alignment;
			focdataindex2.mCtrlp1.EstTheta = focdataindex14.Align1.AlignPos;
			if(focdataindex2.mCtrlp1.IALIGN_EN == DISABLE_FUNCTION)
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;//Align by Vq
		}	
	}
	
	//Assign Id, Iq ref
	focdataindex2.mCtrlp1.Id_Ref = 0;
	focdataindex2.mCtrlp1.Iq_Ref = 0;
}

/**********************************************
* Function Name:	RUN_IPD
* Description: Initial position detection
* Related Parameters in UserPara.h:
1. IPD Mode Enable: IPD_MODE_EN
2. IF Startup Enable: IF_STARTUP_EN(If Disable: Use VF Startup)
**********************************************/
void RUN_IPD(void){
#if((IPD_TIME_BASE==1))
#ifdef EVB_65232
		u8 i = 0;
	switch(focdataindex2.mCtrlp1.IPDpara.ipd_state){
	case IPD_INIT:
			for(i=0;i<=7;i++)//Clear data buffer
			focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[i] = 0;
			focdataindex2.mCtrlp1.IPDpara.ipdphasenumber = 0;
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_BOOTSTRAP_CAP_CHARGE;
			PwmDynamicBrake(&pu);
		break;
	case IPD_FREE:
		focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_HIGHREF; 
		if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 0){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;//DISABLE CMP
			
			AT_CB();//PULSE1: ATCB 
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;//ENABLE CMP
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 1){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			CT_AB();//PULSE2: CTAB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 2){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			AT_BB();//PULSE3: ATBB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 3){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			BT_AB();//PULSE4: BTAB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 4){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			CT_BB();//PULSE5: CTBB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 5){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			BT_CB();//PULSE6: BTCB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 6){
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR &= 0xFFFFFFFE;
			
			AT_CB();//PULSE7: ATCB
			BFTM_EnaCmd(HT_BFTM1,ENABLE);
			HT_CMP0->IER = 0x00000002;
			
			FOC_Delay(IPD_TIMEBASE_CMP_DISABLE_TIME);
			HT_CMP0->CR = 0x9C3A0000;
			HT_CMP0->CR |= 0x00000001;
		}
		else{
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_DATACHECK;
			PwmFreeRun(&pu);
		}
		break;
	case IPD_HIGHREF:
		if(focdataindex2.mCtrlp1.IPDpara.IPD_Time_CAP_Flag){
			focdataindex2.mCtrlp1.IPDpara.IPD_Time_CAP_Flag = 0;
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_LOWREF;
		}
		if(focdataindex2.mCtrlp1.IPDpara.IPD_Time_Out_Flag){
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_END;
		}
		break;
	case IPD_LOWREF:
		if(++focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt > focdataindex2.mCtrlp1.IPDpara.IPDtheta_change_cnt_limit){
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_BOOTSTRAP_CAP_CHARGE;
			PwmDynamicBrake(&pu);
			focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt  = 0;
			focdataindex2.mCtrlp1.IPDpara.ipdphasenumber++;
		}
		break;
	case IPD_BOOTSTRAP_CAP_CHARGE://Bootstrap Capcitor Charge
		if(++focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt > IPD_BOOTSTRAP_CAP_CHARGE_TIME_FOC_CYCLE){
			focdataindex2.mCtrlp1.IPDpara.IPDIdrefhigh_cnt = 0;
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_FREE;
			IO_FREE();
			CMP_ClearFlag(HT_CMP0, CMP_FLAG_RE);		//Clear CMP0 interrupt flag
		}
		break;
	case IPD_DATACHECK://Find the pulse number whcih has minimuum high pulse width
		for(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber=1;focdataindex2.mCtrlp1.IPDpara.ipdphasenumber<=6;focdataindex2.mCtrlp1.IPDpara.ipdphasenumber++){
		 if(focdataindex2.mCtrlp1.IPDpara.ipdphasenumber == 1){
				focdataindex2.mCtrlp1.IPDpara.idmaxvalue = focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[focdataindex2.mCtrlp1.IPDpara.ipdphasenumber];
				focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index = focdataindex2.mCtrlp1.IPDpara.ipdphasenumber;
		 }
		 else{
			if(focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[focdataindex2.mCtrlp1.IPDpara.ipdphasenumber] < focdataindex2.mCtrlp1.IPDpara.idmaxvalue){
				focdataindex2.mCtrlp1.IPDpara.idmaxvalue = focdataindex2.mCtrlp1.IPDpara.IPDidmaxvaluebuf[focdataindex2.mCtrlp1.IPDpara.ipdphasenumber];
				focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index = focdataindex2.mCtrlp1.IPDpara.ipdphasenumber;
			}
		 }
		}
		
		if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 1)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(210.0);
		else if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 2)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(330.0);
		else if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 3)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(150.0);
		else if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 4)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(270.0);
		else if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 5)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(90.0);
		else if(focdataindex2.mCtrlp1.IPDpara.IPDid_buf_index == 6)
			focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta = DEGREE_Q16(30.0);
		
		focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_END;
		break;
	case IPD_END:
		if(focdataindex2.mCtrlp1.mCtrlflag3.bits.IPDMode_EN == DISABLE_FUNCTION){//IPD mode not enabled
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_INIT;		
			focdataindex2.mCtrlp1.EstTheta = focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta;		
			focdataindex13.IFstart1.elec_theta = focdataindex2.mCtrlp1.EstTheta;			
			focdataindex2.mCtrlp1.sless_state = Startup;	
			if(focdataindex2.mCtrlp1.IF_EN == DISABLE_FUNCTION)
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;//Start up by Vq
			else
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
			pu.PwmReturn(&pu);
		}
		else{//IPD mode enabled
			PwmFreeRun(&pu);
			focdataindex2.mCtrlp1.sless_state = IPDTestEND;
		}
		
		if(focdataindex2.mCtrlp1.IPDpara.IPD_Time_Out_Flag == 1){ // BFTM1 Counter overflow
			focdataindex2.mCtrlp1.IPDpara.IPD_Time_Out_Flag = 0;
			PwmFreeRun(&pu);
			focdataindex2.mCtrlp1.sless_state = IPDTestEND;
		}
		
		//Reset the cmp & bftm1 rigister
		HT_CMP0->VALR = DAC_Level;//Reset Over Current DAC Level
		HT_CMP0->IER = 0x00000000;//Disable CMP Interrupt
		BFTM_IntConfig(HT_BFTM1,DISABLE);//Disable BFTM Interrupt
		HT_CMP0->TFR |= 0x02;//Clear CMP Rising Edge Flag
		focdataindex2.mCtrlp1.protflag.bits.OverCurrentErrorEN = 1;//ENABLE OCP mechanism
		HT_MCTM0->CHBRKCTR |= 0x000000001; //BK0E = 0;
		break;
	}
#endif
#else
	focdataindex4.svpwm1.Sector_DET_CNT_LOW_LIM = 0;
	focdataindex2.mCtrlp1.IPDpara.IPDRealId = focdataindex5.park1.Id;
	IPD_FUNC(&focdataindex2.mCtrlp1.IPDpara);//Rnu IPD function
	if(focdataindex2.mCtrlp1.IPDpara.ipd_state == IPD_LOWREF){
		PwmFreeRun(&pu);
		InitIdPID();
		InitIqPID();
		focdataindex2.mCtrlp1.Vd_Ref = 0;
		focdataindex2.mCtrlp1.Vq_Ref = 0;
		focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
	}
	else if(focdataindex2.mCtrlp1.IPDpara.ipd_state == IPD_HIGHREF){
		if(focdataindex2.mCtrlp1.IPDpara.ipdflag.bits.IPD_MODE == 0){
				pu.PwmReturn(&pu);
				focdataindex2.mCtrlp1.Vd_Ref = focdataindex2.mCtrlp1.IPDpara.IPDIdref;
				focdataindex2.mCtrlp1.Vq_Ref = 0;
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;
		}
		else{
				pu.PwmReturn(&pu);
				focdataindex2.mCtrlp1.Id_Ref = focdataindex2.mCtrlp1.IPDpara.IPDIdref;
				focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		}
	}
	else{
		pu.PwmReturn(&pu);
		focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
	}
	if(focdataindex2.mCtrlp1.IPDpara.ipd_state == IPD_END){//IPD END
		if(focdataindex2.mCtrlp1.mCtrlflag3.bits.IPDMode_EN == DISABLE_FUNCTION){//IPD mode not enabled
			focdataindex2.mCtrlp1.IPDpara.ipd_state = IPD_INIT;		
			focdataindex2.mCtrlp1.EstTheta = focdataindex2.mCtrlp1.IPDpara.IPDFinalTheta;		
			focdataindex13.IFstart1.elec_theta = focdataindex2.mCtrlp1.EstTheta;			
			focdataindex2.mCtrlp1.sless_state = Startup;	
			if(focdataindex2.mCtrlp1.IF_EN == DISABLE_FUNCTION)
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1;//Start up by Vq
			focdataindex4.svpwm1.Sector_DET_CNT_LOW_LIM = SEC_CHG_CNT_LOW_LIM;
		}
		else{//IPD mode enabled
			PwmFreeRun(&pu);
			focdataindex2.mCtrlp1.sless_state = IPDTestEND;
			focdataindex4.svpwm1.Sector_DET_CNT_LOW_LIM = SEC_CHG_CNT_LOW_LIM;
		}
	}
	else{	
		focdataindex2.mCtrlp1.EstTheta = focdataindex2.mCtrlp1.IPDpara.IPDTheta;
	}
#endif
}

/**********************************************
* Function Name :	Alignment_FUNC
* Description: Rotor Position Alignmnet
* Related Parameters in UserPara.h:
1. Alignment Enable: ALIGN_EN
2. IAling Enable: SLESS_IALIGN(If Disable: Use VAlign)
3. IF Startup Enable: IF_STARTUP_EN(If Disable: Use VF Startup)
4. PID Resolution: PID_REZ
**********************************************/
void Alignment_FUNC(void){
	s32 Vq_temp;
	focdataindex14.Align1.Align_Cnt++;	
	if(focdataindex14.Align1.Align_Cnt >= (focdataindex14.Align1.Align_time+focdataindex14.Align1.Align_time2)){//Alignment END
		focdataindex14.Align1.Align_Cnt = 0;
		focdataindex13.IFstart1.elec_theta = focdataindex2.mCtrlp1.EstTheta;
#if (ADV_STARTUP_MODE_EN == ENABLE_FUNCTION)		
		focdataindex2.mCtrlp1.sless_state = ADV_STARTUP;
#else
		focdataindex2.mCtrlp1.sless_state = Startup;
#endif
		if(focdataindex2.mCtrlp1.IALIGN_EN == ENABLE_FUNCTION){
			if(focdataindex2.mCtrlp1.IF_EN == ENABLE_FUNCTION){
				focdataindex13.IFstart1.isq_ref = focdataindex2.mCtrlp1.Iq_Ref;//Initialize IF current at state changed moment
			}
			else{
				focdataindex13.IFstart1.isq_ref =  focdataindex3.invpark1.Vq;//Initialize VF voltage at state changed moment
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 1; // Start up by Vq
			}		
		}
		else{
			if(focdataindex2.mCtrlp1.IF_EN == ENABLE_FUNCTION){
				InitIdPID();
				InitIqPID();
#if (PID_REZ == PID_REZ_Q13)
				focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref>>QSHIFT);
#else
				focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref);
#endif
				focdataindex2.mCtrlp1.Vq_Ref = 0;
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
			}
			else{
				focdataindex13.IFstart1.isq_ref =  focdataindex3.invpark1.Vq;//Initialize VF voltage at state changed moment
			}
		}
	}
	else if(focdataindex14.Align1.Align_Cnt>=focdataindex14.Align1.Align_time){
		//Alignment Position2
		focdataindex2.mCtrlp1.EstTheta = focdataindex14.Align1.AlignPos2;
		//Assign Id, Iq ref; Vd, Vq ref
		if(focdataindex2.mCtrlp1.IALIGN_EN == ENABLE_FUNCTION){
			focdataindex2.mCtrlp1.Id_Ref = 0;
			if(focdataindex12.posest_smc1.MOTOR_DIR == 0)
				focdataindex2.mCtrlp1.Iq_Ref = focdataindex14.Align1.AlignCur2;
			else
				focdataindex2.mCtrlp1.Iq_Ref = (-focdataindex14.Align1.AlignCur2);
		}
		else{
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			Vq_temp = HT32_DIV(ALIGN_ADAP_GAIN*32767,focdataindex12.posest_smc1.VBus_value);
			if(focdataindex12.posest_smc1.MOTOR_DIR == 0)
				Vq_temp = ((s32)(Vq_temp) *(s32)(focdataindex14.Align1.Align_vol_duty2)) >> QFORMAT;			
			else
				Vq_temp = ((s32)(Vq_temp) *(s32)(-focdataindex14.Align1.Align_vol_duty2)) >> QFORMAT;
			focdataindex2.mCtrlp1.Vq_Ref = Vq_temp;
		}
	}
	else{
		//Alignment Position1
		focdataindex2.mCtrlp1.EstTheta = focdataindex14.Align1.AlignPos;
		//Assign Id, Iq ref; Vd, Vq ref
		if(focdataindex2.mCtrlp1.IALIGN_EN == ENABLE_FUNCTION){
			focdataindex2.mCtrlp1.Id_Ref = 0;
			if(focdataindex12.posest_smc1.MOTOR_DIR == 0)
				focdataindex2.mCtrlp1.Iq_Ref = focdataindex14.Align1.AlignCur;
			else
				focdataindex2.mCtrlp1.Iq_Ref = (-focdataindex14.Align1.AlignCur);
		}
		else{
			focdataindex2.mCtrlp1.Vd_Ref = 0;
			Vq_temp = HT32_DIV(ALIGN_ADAP_GAIN*32767,focdataindex12.posest_smc1.VBus_value);
			if(focdataindex12.posest_smc1.MOTOR_DIR == 0)
				Vq_temp = ((s32)(Vq_temp) *(s32)(focdataindex14.Align1.Align_vol_duty)) >> QFORMAT;			
			else
				Vq_temp = ((s32)(Vq_temp) *(s32)(-focdataindex14.Align1.Align_vol_duty)) >> QFORMAT;
			focdataindex2.mCtrlp1.Vq_Ref = Vq_temp;
		}
	}
}

/**********************************************
* Function Name: Startup_FUNC
* Description: Open Loop Startup
* Related Parameters in UserPara.h:
1. I/F mode Enable: IF_MODE_EN
**********************************************/
void Startup_FUNC(void){
	s32 Vq_temp;
	//Assign Id, Iq ref; Vd, Vq ref
	if(focdataindex2.mCtrlp1.IF_EN == ENABLE_FUNCTION){		
		focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.Iq_Ref = focdataindex13.IFstart1.isq_ref;
	}
	else{
		focdataindex2.mCtrlp1.Vd_Ref = 0;
		Vq_temp = HT32_DIV(ALIGN_ADAP_GAIN*32767,focdataindex12.posest_smc1.VBus_value);
		Vq_temp = ((s32)(Vq_temp) *(s32)(focdataindex13.IFstart1.isq_ref)) >> QFORMAT;	
		focdataindex2.mCtrlp1.Vq_Ref = Vq_temp;
	}
}

/**********************************************
* Function Name :	Startup_Trans_SUB_FUNC
* Description: Decide sensorless state jump to Connect or FRONT_CLOSED_LOOP
* Related Parameters in UserPara.h:  
1. Linear Connection Enable: CON2CLO_LINEAR_CONN_EN
2. Connecting Theta Error: CON2CLO_THETA_ERROR_DEGREE
**********************************************/
void Startup_Trans_SUB_FUNC(void){	
	s16 theta_err_temp;
	theta_err_temp = focdataindex12.posest_smc1.EstTheta - focdataindex2.mCtrlp1.EstTheta;
	if((_IQabs(theta_err_temp)) <= focdataindex12.posest_smc1.con2clo_theta_thres){
		focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG = 1;
	}
	
	/*focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG = 1 : 
	Elec.theta error between Startup & SMO is less than connecting theta error*/
	if(focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG){	
		focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG = 0;
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;
		//Changed to current control from voltage control
		if(focdataindex2.mCtrlp1.IF_EN == DISABLE_FUNCTION){
		InitIdPID();
		InitIqPID();
#if (PID_REZ == PID_REZ_Q13)
			focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref>>QSHIFT);
#else
			focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref);
#endif
#if(VQ_FOC==1)
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.Vq_Ref;
#else
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex5.park1.Iq;
#endif
			focdataindex2.mCtrlp1.Vq_Ref = 0;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		}
		focdataindex13.IFstart1.IFADV_last_smo_theta = focdataindex12.posest_smc1.EstTheta;
		focdataindex2.mCtrlp1.sless_state = FRONT_CLOSED_LOOP;
	}
	else{
#if (CON2CLO_LINEAR_CONN_EN == ENABLE_FUNCTION)
		//Get init. value of elec. theta
		focdataindex12.posest_smc1.con2clo_theta_buf = focdataindex2.mCtrlp1.EstTheta;
		CON2CLO_RAMP_CALC(&focdataindex12.posest_smc1);
#endif
		//Changed to current control from voltage control
		if(focdataindex2.mCtrlp1.IF_EN == DISABLE_FUNCTION){
			InitIdPID();
			InitIqPID();
#if (PID_REZ == PID_REZ_Q13)
			focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref>>QSHIFT);
#else
			focdataindex8.pidiq1.Ui = (focdataindex2.mCtrlp1.Vq_Ref);
#endif
#if(VQ_FOC==1)
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex2.mCtrlp1.Vq_Ref;
#else
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex5.park1.Iq;
#endif
			focdataindex2.mCtrlp1.Vq_Ref = 0;
			focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
		}
		focdataindex2.mCtrlp1.sless_state = Connect;
	}
}

/**********************************************
* Function Name :	Startup_Trans_FUNC
* Related Parameters in UserPara.h:  
1. IF Startup Enable: IF_STARTUP_EN(If Disable: Use VF Startup)
2. PID Resolution: PID_REZ
**********************************************/
void Startup_Trans_FUNC(void){
	Startup_Trans_SUB_FUNC();
}

/**********************************************
* Function Name :	Connect_FUNC
* Description:  Electrical Theta Connection between Startup & Closed Loop 
* Related Parameters in UserPara.h:
1. Linear Connection Enable: CON2CLO_LINEAR_CONN_EN
2. Connecting Theta Error: CON2CLO_THETA_ERROR_DEGREE
3. Non Linear Connection Theta Error Gain: NONLINEAR_CONN_THETA_ERROR_GAIN_PCT
4. Non Linear Connection Delta Theta Gain: NONLINEAR_CONN_DELTA_THETA_GAIN_PCT
5. Connect Time Out: CON2CLO_LIM_TIME_MSEC
**********************************************/
void Connect_FUNC(void){
	//Elec. theta connecting function between Connect and CLOSED_LOOP state
#if(CON2CLO_LINEAR_CONN_EN == ENABLE_FUNCTION)//Linear Connection
	s16 theta_err;
	if(focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG == 0){
		CON2CLO_FUNC(&focdataindex12.posest_smc1);
		focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.con2clo_theta_buf;
		if(focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG){
			theta_err = (s16)(focdataindex12.posest_smc1.EstTheta - focdataindex2.mCtrlp1.EstTheta);
			if((_IQabs(theta_err)) <= focdataindex12.posest_smc1.con2clo_theta_thres){	
				focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;
				focdataindex12.posest_smc1.posest_flag.bits.CON2CLO_Check_FLAG = 0;
				focdataindex13.IFstart1.IFADV_last_smo_theta = focdataindex12.posest_smc1.EstTheta;
				focdataindex2.mCtrlp1.sless_state = FRONT_CLOSED_LOOP;
			}
		}
	}
#else //Non Linear Connection
	s16 sless_connect_theta_diff;
	sless_connect_theta_diff = (s16)(focdataindex12.posest_smc1.EstTheta - focdataindex2.mCtrlp1.EstTheta);
	if((_IQabs(sless_connect_theta_diff)) > focdataindex12.posest_smc1.con2clo_theta_thres){
			
			focdataindex2.mCtrlp1.EstTheta = focdataindex2.mCtrlp1.EstTheta\
			+ _IQmpy((focdataindex12.posest_smc1.con2clo_fdtheta),focdataindex12.posest_smc1.nonlinear_conn_delta_theta_gain)\
			+ _IQmpy(sless_connect_theta_diff,focdataindex12.posest_smc1.nonlinear_conn_theta_err_gain);
	}
	else{
		focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;
		focdataindex13.IFstart1.IFADV_last_smo_theta = focdataindex12.posest_smc1.EstTheta;
		focdataindex2.mCtrlp1.sless_state = FRONT_CLOSED_LOOP;
	}
#endif
}

/**********************************************
* Function Name: Front_CLO_FUNC
* Description: Current Closed Loop Control 
* Related Parameters in UserPara.h:
1. Front Closed Loop Limited Time: FRONT_CLO_LIM_TIME_MSEC
**********************************************/
void Front_CLO_FUNC(void){
	focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;
}

/**********************************************
* Function Name :	CLO_UnderSPD_DET
* Description: Under Speed Detection
* Related Parameters in UserPara.h:
1. Under Speed Level: SENSORLESS_SYNSPD_L_PCT
2. Under Speed Time: SENSORLESS_LOWSPDDET_CNT_MSEC
**********************************************/
void CLO_UnderSPD_DET(void){
	s16 Spd_fbk_tmp;
	s32 Spd_check_buf;
	
	if(focdataindex12.posest_smc1.Spd_fbk < 0){
		Spd_fbk_tmp = -focdataindex12.posest_smc1.Spd_fbk; 
	}
	else{
		Spd_fbk_tmp = focdataindex12.posest_smc1.Spd_fbk; 
	}
	
	if(Spd_fbk_tmp < (focdataindex2.mCtrlp1.SynSpd_L)){//(Motor speed < Under speed level)		
		if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.low_spddet_cnt_limit){
			focdataindex2.mCtrlp1.sless_cnt = 0;
			focdataindex2.mCtrlp1.sless_state = UnderSpeedError;
		}
	}
	else{
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl)//Speed control
			Spd_check_buf = ((s32)(focdataindex2.mCtrlp1.Spd_Ref) * (s32)(focdataindex12.posest_smc1.Spd_fbk));//(Motor speed * Speed reference <0)
		else//Torque control
			Spd_check_buf = ((s32)(focdataindex2.mCtrlp1.Iq_Ref) * (s32)(focdataindex12.posest_smc1.Spd_fbk));//(Motor speed * Iq reference <0)
		
		if(Spd_check_buf < 0){
			if(++focdataindex2.mCtrlp1.sless_cnt > focdataindex2.mCtrlp1.low_spddet_cnt_limit){
				focdataindex2.mCtrlp1.sless_cnt = 0;
				focdataindex2.mCtrlp1.sless_state = UnderSpeedError;
			}
		}
	}
	
	//Id error detection
	if((_IQabs(focdataindex2.mCtrlp1.Id_Ref-focdataindex5.park1.Id)) >= focdataindex2.mCtrlp1.Id_err_thr){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_state = UnderSpeedError;		
	}
}

/**********************************************
* Function Name :	CLO_OVERSPD_DET
* Description: Over Speed Detection
* Related Parameters in UserPara.h:
1. Over Speed Level: OVER_SPD_LEVEL_RPM
2. Over Speed Time: SENSORLESS_OVERSPD_CNT_MSEC
**********************************************/
void CLO_OVERSPD_DET(void){
	s16 Spd_fbk_tmp = 0;
	if(focdataindex12.posest_smc1.Spd_fbk < 0){
		Spd_fbk_tmp = -focdataindex12.posest_smc1.Spd_fbk; 
	}
	else{
		Spd_fbk_tmp = focdataindex12.posest_smc1.Spd_fbk; 
	}
	
	if(Spd_fbk_tmp >= focdataindex2.mCtrlp1.OverSpeedLevel){//Motor speed > Over speed level
		if(++focdataindex2.mCtrlp1.OverSpeedCnt >focdataindex2.mCtrlp1.OverSpeedCntlimit){
			focdataindex2.mCtrlp1.OverSpeedCnt = 0;
			focdataindex2.mCtrlp1.sless_state = OverSpeedError;
		}	
	}
}

/**********************************************
* Function Name :	Closed_loop_FUNC
* Description: Speed Closed Loop Control 
* Related Parameters in UserPara.h:
1. Motor Direction Changed Brake Speed Level: MBRAKE_SPD_LEVEL_RPM
**********************************************/
void Closed_loop_FUNC(void){
	focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;	
#if (SPD_CTRL_SYN_FOC == ENABLE_FUNCTION)			
	SLESS_CLO_CONTROLLER();//Speed Loop Controller
#endif

#if (FW_EN == ENABLE_FUNCTION)	
	focdataindex2.mCtrlp1.Id_Ref = (focdataindex21.fw_para.Id_ref);
#endif
}

/**********************************************
* Function Name :	PWM_FREE_FUNC
* Description: 
**********************************************/
void PWM_FREE_FUNC(void){
	if(++focdataindex2.mCtrlp1.sless_cnt>=2){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		switch(focdataindex2.mCtrlp1.pwm_free_state){
			case PWM_FREE_NON:
				
				break;
			case PWM_FREE_STARTUP_DELAY:
				focdataindex2.mCtrlp1.sless_state = StartupDelay;
				focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL = 0;
				InitIdPID();
				InitIqPID();
				pu.PwmReturn(&pu);
				break;			
			case PWM_FREE_BRAKE_ERR:
				focdataindex2.mCtrlp1.sless_state = Brake_error;
				pu.PwmFree(&pu);
				break;
			case PWM_FREE_IDLE:
				focdataindex2.mCtrlp1.sless_state = SLESSIdle;
				pu.PwmFree(&pu);
				break;
			case PWM_FREE_BEMF_BRAKE:
				focdataindex2.mCtrlp1.sless_state = BEMF_Brake;
				pu.PwmBrake(&pu);
				break;
		}
	}
}

/**********************************************
* Function Name :	ADV_Startup_FUNC
* Related Parameters in UserPara.h:
* 
**********************************************/
void ADV_Startup_SUB_FUNC(void){
	s16 theta_err_temp;
	
	theta_err_temp = focdataindex12.posest_smc1.EstTheta - focdataindex2.mCtrlp1.EstTheta;
	if((_IQabs(theta_err_temp)) <= focdataindex12.posest_smc1.con2clo_theta_thres){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_state = FRONT_CLOSED_LOOP;
		focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;
		focdataindex13.IFstart1.IFADV_last_smo_theta = focdataindex12.posest_smc1.EstTheta;
		focdataindex13.IFstart1.IFADV_delta_theta_acc = 0;
	}
	else{
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex2.mCtrlp1.sless_state = Connect;
	}
}

void ADV_Startup_FUNC(void){
	s32 Vq_temp;

	if(++focdataindex2.mCtrlp1.sless_cnt >= focdataindex2.mCtrlp1.IF_Startup_Rate){
		focdataindex2.mCtrlp1.sless_cnt = 0;
		focdataindex13.IFstart1.IFcmddir = focdataindex12.posest_smc1.MOTOR_DIR;
		focdataindex13.IFstart1.IFADV_smo_theta = focdataindex12.posest_smc1.EstTheta;
		IF_ADV_START_FUNC(&focdataindex13.IFstart1);					
		focdataindex2.mCtrlp1.EstTheta = focdataindex13.IFstart1.elec_theta;	
		
		if(focdataindex13.IFstart1.IFADVstate == IFADV_END){
			focdataindex13.IFstart1.IFstate = IF_Init;
			focdataindex2.mCtrlp1.sless_cnt  = 0;
			focdataindex13.IFstart1.IFADVstate = IFADV_NORMAL;
			focdataindex2.mCtrlp1.sless_state = Startup_Trans;
		}
		
		//Advanced startup over limited time
		if(focdataindex13.IFstart1.IFstate == IF_IFEND){
			focdataindex2.mCtrlp1.sless_cnt  = 0;
			focdataindex2.mCtrlp1.sless_state = UnderSpeedError;
		}
	}
	
	//Assign Id, Iq ref; Vd, Vq ref
	if(focdataindex2.mCtrlp1.IF_EN == ENABLE_FUNCTION){		
		focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
		focdataindex2.mCtrlp1.Iq_Ref = focdataindex13.IFstart1.isq_ref;
	}
	else{
		focdataindex2.mCtrlp1.Vd_Ref = 0;
		Vq_temp = HT32_DIV(ALIGN_ADAP_GAIN*32767,focdataindex12.posest_smc1.VBus_value);
		Vq_temp = ((s32)(Vq_temp) *(s32)(focdataindex13.IFstart1.isq_ref)) >> QFORMAT;	
		focdataindex2.mCtrlp1.Vq_Ref = Vq_temp;
	}
}

/**********************************************
* Function Name :	SensorlessCtrlStateMachine
* Description :		Sensorless control state machine
*
**********************************************/
void SensorlessCtrlStateMachine(void)
{
	switch(focdataindex2.mCtrlp1.sless_state)
	{
		case PhaseLack_Check_Delay:
			/*1. Jump to PhaseLack_Check state: PHASELACK_CHECK_SW Enable*/
			/*2. Jump to SLESS_IDLE state: PHASELACK_CHECK_SW Disable*/
			PhaseLack_Check_Delay_FUNC();
				break;
		case PhaseLack_Check:
			/*1. Jump to SLESSIdle state: Function END & NON Phase Lack*/
			/*2. Jump to PhaseLack_Check_error state: Phase Lack*/
			PhaseLack_Check_FUNC();
				break;
		case SLESSIdle:
			/*1. Jump to SLESSInit state: a.Speed control: speed command > under speed level; b.Current control: torque command not equal to 0*/		
			SLESSIdle_FUNC();
				break;
		case SLESSInit:
			/*Jump tp SpdDete state: (Initialization END)*/
				break;
		case SpdDet:
			/*1. Jump to Closed-loop state: (Motor speed > on-fly speed) and (Motor Direction of Rotation is identical to commamd)*/
			/*2. Jump to Active_Brake state: (Motor speed > on-fly speed) and (Motor Direction of Rotation is not identical to commamd) and (Active brake enabled)*/
			/*3. Jump to BEMF_Brake state: (Motor speed > on-fly speed) and (Motor Direction of Rotation is not identical to commamd) and (Active brake disabled)*/
			/*4. Jump to BEMF_Brake state: (Time over startup speeed detect time)*/
#ifdef ONE_SHUNT_FOC
			BEMF_SPD_CALC();
#endif		
				break;
		case ONFLY_SPD_CHK:
			/*Jump to Closed Loop state: SMO estimated speed information convergence*/
			focdataindex2.mCtrlp1.EstTheta = focdataindex12.posest_smc1.EstTheta;	
				break;
		case BEMF_Brake://Back-emf brake
			/*1. Jump to StartupDelay state: Motor Standstill*/
			/*2. Jump to Brake_error state: Time out*/
			BEMF_Brake_FUNC();
				break;
		case Active_Brake:
			/*1. Jump to BEMF_Brake state: Motro speed less than Active brake lower limit speed*/
			/*2. Jump to Brake_error state: Time out*/
			Active_Brake_FUNC();
				break;
		case StartupDelay:
			/*1. Jump to IPD state: (Time > Startup delay time) and (IPD function enabled)*/
			/*2. Jump to Alignment state: (Time > Startup delay time) and (IPD disabled)*/
			StartupDelay_FUNC();
				break;
		case IPD:
			/*1. Jump to Startup state: (IPD function END) and (IPD mode disabled)*/
			/*2. Jump to IPDTestEND state: (IPD function END) and (IPD mode enabled)*/
			RUN_IPD();
				break;
		case Alignment:
			/*1. Jump to Startup state: (Alignment function END)*/
			Alignment_FUNC();
				break;
		case Startup:
			/*1.Jump to Startup_Trans state: Startup END & Startup test disable*/
			/*2.Jump to IFTestEND state: Startup END & Startup test enable & Advanced startup disable*/
			/*3.Jump to Idle state: Command Direction is changed*/
			/*4.Jump to UnderSpeedError state: Advanced startup time out*/
			Startup_FUNC();
				break;
		case Startup_Trans:
			/*1.Jump to Connect state: The difference between current electrical theta and SMO estimated theta is greater than threshold*/
			/*2.Jump to FRONT_CLOSED_LOOP: The difference between current electrical theta and SMO estimated theta is less than threshold*/
			Startup_Trans_FUNC();
				break;
		case Connect:
			/*1.Jump to UnderSpeedError state: Over connection limited time*/
			/*2.Jump to FRONT_CLOSED_LOOP: The difference between current electrical theta and SMO estimated theta is less than threshold*/
			/*3.Jump to Idle state: Command Direction is changed*/
			Connect_FUNC();
				break;
		case FRONT_CLOSED_LOOP:
			/*1. Jump to ClOSED-LOOP: Over front closed loop limited time*/
			/*2. Jump to Idle state: Command Direction is changed*/
			Front_CLO_FUNC();
				break;
		case CLOSED_LOOP:						  
			/*1. Jump to Idle state: Command Direction is changed*/
			/*2. Jump to UnderSpeedError state: Motor speed < Under speed level*/
			/*3. Jump to OverSpeedError state: Motor speed > Over speed level*/
			Closed_loop_FUNC();
				break;
		case PWM_FREE:
			//For 1-shunt FOC use. MCTM & I/O transition.
			PWM_FREE_FUNC();
				break;
		case UnderSpeedError:
			focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.UnderSpeedErrorFlag = 1;
			pu.PwmFree(&pu);
				break;		
		case OverSpeedError:
			focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverSpeedErrorFlag = 1;
			pu.PwmFree(&pu);
				break;
		case Brake_error:
			focdataindex2.mCtrlp1.mCtrl_Error_flag2.bits.BrakeErrorFlag = 1;
				break;
		case IFTestEND:
			
				break;
		case IPDTestEND:
			
				break;
		case PhaseLack_Check_error:
			focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.LackPhaseErrorFlag = 1;
				break;
		case ADV_STARTUP:
			ADV_Startup_FUNC();
				break;
		case CYCLE_BEMF_BRAKE_RELEASE:
			BEMF_Brake_FUNC2();
				break;
	}	
}
#endif

//Current control power limitation
void CUR_MODE_POW_LIM(void){
	if((s32)((s32)(focdataindex2.mCtrlp1.DC_Link_Current) * (s32)(focdataindex2.mCtrlp1.pow_lim_vol_fbk)) \
		>= ((s32)(focdataindex2.mCtrlp1.pow_lim_cur) * (s32)(focdataindex2.mCtrlp1.pow_lim_vol))){
		if(focdataindex2.mCtrlp1.Iq_Ref> 0){
			focdataindex2.mCtrlp1.Iq_Ref -= focdataindex2.mCtrlp1.Iq_risingstep;
		}
		else if(focdataindex2.mCtrlp1.Iq_Ref< 0){
			focdataindex2.mCtrlp1.Iq_Ref += focdataindex2.mCtrlp1.Iq_risingstep;
		}
	}
	else{
		focdataindex2.mCtrlp1.Iq_Ref = Ramp_Controller(focdataindex2.mCtrlp1.IQ_CMD,focdataindex2.mCtrlp1.Iq_Ref\
		,focdataindex2.mCtrlp1.Iq_risingstep,focdataindex2.mCtrlp1.Iq_fallingstep);
	}
}
//Speed control power limitation
void SPD_MODE_POW_LIM(s32 *pos_lim, s32 *neg_lim, s32 *pid_ui){
	if((s32)((s32)(focdataindex2.mCtrlp1.DC_Link_Current) * (s32)(focdataindex2.mCtrlp1.pow_lim_vol_fbk)) \
		>= ((s32)(focdataindex2.mCtrlp1.pow_lim_cur) * (s32)(focdataindex2.mCtrlp1.pow_lim_vol))){
		(*pos_lim) -= focdataindex2.mCtrlp1.pow_lim_cur_step;
		(*neg_lim) = (-(*pos_lim));
		if((*pid_ui) > (*pos_lim))
			(*pid_ui) = (*pos_lim);
		else if((*pid_ui) < (*neg_lim))
			(*pid_ui) = (*neg_lim);
	}
	else{
		*pos_lim += focdataindex2.mCtrlp1.pow_lim_cur_step;
		*neg_lim = (-(*pos_lim));
#ifdef SLESS_CTRL
		if((*pos_lim) > SLESSSPD_PID_INTEGRAL_OUTMAX){
			(*pos_lim) = SLESSSPD_PID_INTEGRAL_OUTMAX;
			(*neg_lim) = (-(*pos_lim));
		}
#endif
#ifdef HALL_CTRL
		if((*pos_lim) > SPD_PID_INTEGRAL_OUTMAX){
			(*pos_lim) = SPD_PID_INTEGRAL_OUTMAX;
			(*neg_lim) = (-(*pos_lim));
		}
#endif		
	}
}

void HALL_CLO_CONTROLLER(void){
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){//Torque Control	
#if (FW_EN == DISABLE_FUNCTION) 
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#endif	
		if(focdataindex2.mCtrlp1.POW_CTRL_EN){//Power control mechanism
			CUR_MODE_POW_LIM();
		}
		else{
			focdataindex2.mCtrlp1.Iq_Ref = Ramp_Controller(focdataindex2.mCtrlp1.IQ_CMD,focdataindex2.mCtrlp1.Iq_Ref\
			,focdataindex2.mCtrlp1.Iq_risingstep,focdataindex2.mCtrlp1.Iq_fallingstep);
		}
	}
	else if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){//Speed Control
		if(++focdataindex2.mCtrlp1.current_control_tick_cnt >= focdataindex2.mCtrlp1.speed_control_tick)			
		{				
			focdataindex2.mCtrlp1.current_control_tick_cnt = 0;
			focdataindex2.mCtrlp1.Spd_Ref = Ramp_Controller(focdataindex2.mCtrlp1.Spd_CMD,focdataindex2.mCtrlp1.Spd_Ref,focdataindex2.mCtrlp1.Spd_risingstep,focdataindex2.mCtrlp1.Spd_fallingstep);
			//Power control mechanism
			if(focdataindex2.mCtrlp1.POW_CTRL_EN){
				SPD_MODE_POW_LIM(&focdataindex9.pidhallspd1.OutMax,&focdataindex9.pidhallspd1.OutMin,&focdataindex9.pidhallspd1.Ui);
			}
			//Power control mechanism end
#if (PID_REZ == PID_REZ_Q13)
			focdataindex9.pidhallspd1.Ref = focdataindex2.mCtrlp1.Spd_Ref>>QSHIFT;
			focdataindex9.pidhallspd1.Fdb = focdataindex2.mCtrlp1.Spd_Fbk>>QSHIFT;
			PID_FUNC1(&focdataindex9.pidhallspd1);
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex9.pidhallspd1.Out<<QSHIFT;	
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#else
			focdataindex9.pidhallspd1.Ref = focdataindex2.mCtrlp1.Spd_Ref;
			focdataindex9.pidhallspd1.Fdb = focdataindex2.mCtrlp1.Spd_Fbk;
			PID_FUNC1(&focdataindex9.pidhallspd1);
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex9.pidhallspd1.Out;	
#if (FW_EN == DISABLE_FUNCTION) 
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#endif	
#endif
		}
	}
}

void SLESS_CLO_CONTROLLER(void){
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){//Torque Control	
#if (FW_EN == DISABLE_FUNCTION) 
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#endif	
		if(focdataindex2.mCtrlp1.POW_CTRL_EN){//Power control mechanism
			CUR_MODE_POW_LIM();
		}
		else{
			focdataindex2.mCtrlp1.Iq_Ref = Ramp_Controller(focdataindex2.mCtrlp1.IQ_CMD,focdataindex2.mCtrlp1.Iq_Ref\
			,focdataindex2.mCtrlp1.Iq_risingstep,focdataindex2.mCtrlp1.Iq_fallingstep);		
		}
		//Power control mechanism end	
#if ((ANTI_RGP_EN == 1) && (FW_EN == DISABLE_FUNCTION))//Anti regeneration power to power source
		if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){
			if((focdataindex2.mCtrlp1.IQ_CMD >0) && (focdataindex2.mCtrlp1.Iq_Ref > 0))
				focdataindex2.mCtrlp1.Iq_Ref = 0;
			else if((focdataindex2.mCtrlp1.IQ_CMD <0) && (focdataindex2.mCtrlp1.Iq_Ref < 0))
				focdataindex2.mCtrlp1.Iq_Ref = 0;
		}

		if((focdataindex2.mCtrlp1.Spd_Fbk > 0) && (focdataindex2.mCtrlp1.Iq_Ref < 0)){
			focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
		}
		else if((focdataindex2.mCtrlp1.Spd_Fbk < 0) && (focdataindex2.mCtrlp1.Iq_Ref > 0)){
			focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
		}
#endif
	}
	else if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){//Speed Control
		if(++focdataindex2.mCtrlp1.current_control_tick_cnt >= focdataindex2.mCtrlp1.speed_control_tick){
			focdataindex2.mCtrlp1.current_control_tick_cnt = 0;	
			focdataindex2.mCtrlp1.Spd_Ref = Ramp_Controller(focdataindex2.mCtrlp1.Spd_CMD,focdataindex2.mCtrlp1.Spd_Ref,focdataindex2.mCtrlp1.Spd_risingstep,focdataindex2.mCtrlp1.Spd_fallingstep);
#if (PID_REZ == PID_REZ_Q13)	
			focdataindex10.pidslessspd1.Ref = (focdataindex2.mCtrlp1.Spd_Ref>>QSHIFT);
			focdataindex10.pidslessspd1.Fdb = (focdataindex2.mCtrlp1.Spd_Fbk>>QSHIFT);
#else
			focdataindex10.pidslessspd1.Ref = focdataindex2.mCtrlp1.Spd_Ref;
			focdataindex10.pidslessspd1.Fdb = focdataindex2.mCtrlp1.Spd_Fbk;
#endif
#if (ANTI_RGP_EN == 1)//Anti regeneration power to power source
			if(focdataindex2.mCtrlp1.mCtrlflag2.bits.DIR_CHG_FLAG == 1){
				if((focdataindex2.mCtrlp1.Spd_CMD >0) && (focdataindex2.mCtrlp1.Spd_Ref > 0))
						focdataindex2.mCtrlp1.Spd_Ref = 0;
				else if((focdataindex2.mCtrlp1.Spd_CMD <0) && (focdataindex2.mCtrlp1.Spd_Ref < 0))
						focdataindex2.mCtrlp1.Spd_Ref = 0;
			}
#endif		
			//Power control mechanism
			if(focdataindex2.mCtrlp1.POW_CTRL_EN){
				SPD_MODE_POW_LIM(&focdataindex10.pidslessspd1.OutMax,&focdataindex10.pidslessspd1.OutMin,&focdataindex10.pidslessspd1.Ui);
			}
			else{
				focdataindex10.pidslessspd1.OutMax = SLESSSPD_PID_OUTMAX;
				focdataindex10.pidslessspd1.OutMin = SLESSSPD_PID_OUTMIN;
			}
			//Power control mechanism end
#if (PID_REZ == PID_REZ_Q13)				
			PID_FUNC1(&focdataindex10.pidslessspd1);			
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex10.pidslessspd1.Out<<QSHIFT;
#if (FW_EN == DISABLE_FUNCTION) 
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#endif		
#else
			PID_FUNC1(&focdataindex10.pidslessspd1);		
			focdataindex2.mCtrlp1.Iq_Ref = focdataindex10.pidslessspd1.Out;
#if (FW_EN == DISABLE_FUNCTION) 
			focdataindex2.mCtrlp1.Id_Ref = _IQ(0.0);
#endif			
#endif
			
#if ((ANTI_RGP_EN == 1) && (FW_EN == DISABLE_FUNCTION))//Anti regeneration power to power source
			if((focdataindex2.mCtrlp1.Spd_Fbk > 0) && (focdataindex2.mCtrlp1.Iq_Ref < 0)){
				focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
			}
			else if((focdataindex2.mCtrlp1.Spd_Fbk < 0) && (focdataindex2.mCtrlp1.Iq_Ref > 0)){
				focdataindex2.mCtrlp1.Iq_Ref = _IQ(0.0);
			}
#endif					
		}
	}
}

/**********************************************
* Function Name :	MotorCMDDIRDetection
* Description :		Detect speed command & current command direction
*
**********************************************/
void MotorCMDDIRDetection(void)
{
#if HALL_CTRL		
	if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){//Speed Control
		if(focdataindex2.mCtrlp1.Spd_CMD>0)
			focdataindex16.hpara1.CmdRotateDirection = Forward;
		else if(focdataindex2.mCtrlp1.Spd_CMD<0)	
			focdataindex16.hpara1.CmdRotateDirection = Reverse;	
		else
			focdataindex16.hpara1.CmdRotateDirection = Unknow;	
	}
	else if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){//Torque Control	
		if(focdataindex2.mCtrlp1.IQ_CMD>0)
			focdataindex16.hpara1.CmdRotateDirection = Forward;
		else if(focdataindex2.mCtrlp1.IQ_CMD<0)	
			focdataindex16.hpara1.CmdRotateDirection = Reverse;	
		else
			focdataindex16.hpara1.CmdRotateDirection = Unknow;
	}
#endif
}

#pragma arm section code = "MCTRL_CODE"


//// 转速到频率的转换函数  20250925
//uint32_t rpm_to_period_ms(uint32_t rpm)
//{
//	int32_t freq_hz;
//	uint32_t half_period_ms;
//	
//    if (rpm == 0) return 100; // 停止时输出10Hz
//    
//    // RPM转Hz：rpm/60
//    freq_hz = rpm / 60;
//    
//    // Hz转周期(ms)：1000/freq_hz
//    // 但这是全周期，我们需要半周期（因为每次翻转是半周期）
//    half_period_ms = 500 / freq_hz;
//    
//    // 限制范围：1ms到100ms
//    if (half_period_ms < 1) half_period_ms = 1;
//    if (half_period_ms > 100) half_period_ms = 100;
//    
//    return half_period_ms;
//}

void MotorCtrl(void)
{	
	
#if (CIRCLE_LIM_EN == DISABLE_FUNCTION)	
	s32 VS_Square_temp;
#if (VQ_SQUARE_ROOT_LIM == DISABLE_FUNCTION)
	s32 vq_temp;
	s32 vq_square;
	s32 vq_square_target;
#endif
#endif

#if (FW_EN == ENABLE_FUNCTION)	
	s32 id_ref_temp;
	s32 iq_ref_temp;
	s32 Iq_square_temp;
#endif

	MotorCMDDIRDetection();
	
	//Calculate phase current:Ia, Ib, Ic
#ifdef TWO_SHUNT_FOC
	cur_smp_2shunt(&focdataindex15.cursamp1,&focdataindex6.clark1);
#elif defined(ONE_SHUNT_FOC)
	focdataindex15.cursamp1.sector = focdataindex2.mCtrlp1.svsec[0];
	cur_smp_1shunt(&focdataindex15.cursamp1,&focdataindex6.clark1);
#else	
#endif
		
	//Clark
	Clark(&focdataindex6.clark1);
			
	//Position(Electrical estimated theta) & Speed(Electrical frequency) estimator
#if HALL_CTRL	
	focdataindex2.mCtrlp1.EstTheta = focdataindex16.hpara1.H_EstTheta;
	focdataindex2.mCtrlp1.Spd_Fbk = focdataindex16.hpara1.Spd_fbk;
#endif

#ifdef SLESS_CTRL	
#ifdef ONE_SHUNT_FOC
	if(focdataindex2.mCtrlp1.sless_state > SpdDet){
		focdataindex12.posest_smc1.Ialpha = focdataindex6.clark1.Ialpha;
		focdataindex12.posest_smc1.Ibeta = focdataindex6.clark1.Ibeta;
		focdataindex12.posest_smc1.Valpha = focdataindex3.invpark1.Valpha;
		focdataindex12.posest_smc1.Vbeta = focdataindex3.invpark1.Vbeta;
#if (SLESS_EST_TYPE == EST_NFO)
		NFO(&focdataindex22.nfo_para, &focdataindex12.posest_smc1);
		focdataindex12.posest_smc1.EstTheta = focdataindex22.nfo_para.EstTheta;
		NFO_SPD_CALC(&focdataindex22.nfo_para, &focdataindex12.posest_smc1);
#else
		SMCPOSEstimator(&focdataindex12.posest_smc1);
#endif		
		focdataindex2.mCtrlp1.Spd_Fbk = focdataindex12.posest_smc1.Spd_fbk;	
	}
#else
	if(focdataindex2.mCtrlp1.sless_state >= SpdDet){
		focdataindex12.posest_smc1.Ialpha = focdataindex6.clark1.Ialpha;
		focdataindex12.posest_smc1.Ibeta = focdataindex6.clark1.Ibeta;
		focdataindex12.posest_smc1.Valpha = focdataindex3.invpark1.Valpha;
		focdataindex12.posest_smc1.Vbeta = focdataindex3.invpark1.Vbeta;		
#if (SLESS_EST_TYPE == EST_NFO)
		NFO(&focdataindex22.nfo_para, &focdataindex12.posest_smc1);
		focdataindex12.posest_smc1.EstTheta = focdataindex22.nfo_para.EstTheta;
		NFO_SPD_CALC(&focdataindex22.nfo_para, &focdataindex12.posest_smc1);
#else
		SMCPOSEstimator(&focdataindex12.posest_smc1);		
#endif	
		focdataindex2.mCtrlp1.Spd_Fbk = focdataindex12.posest_smc1.Spd_fbk;
	}
#endif

#endif
	
	//Sensorless control state machine
#ifdef SLESS_CTRL	
		SensorlessCtrlStateMachine();	
#endif
	
	//Step rising & falling controller for compensated theta
	if(focdataindex2.mCtrlp1.RealThetaComp < (s16)(focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp)){
		focdataindex2.mCtrlp1.RealThetaComp += focdataindex2.mCtrlp1.ThetaCompStep;
	}
	else if(focdataindex2.mCtrlp1.RealThetaComp > (s16)(focdataindex2.mCtrlp1.ThetaCompPara.ThetaComp)){
		focdataindex2.mCtrlp1.RealThetaComp -= focdataindex2.mCtrlp1.ThetaCompStep;
	}
	
	//Calculate FOC theta =  Electrical estimated theta +  compensated theta
	if(focdataindex2.mCtrlp1.Spd_Fbk > 0)
		focdataindex2.mCtrlp1.Theta = focdataindex2.mCtrlp1.EstTheta + focdataindex2.mCtrlp1.RealThetaComp;
	else if(focdataindex2.mCtrlp1.Spd_Fbk < 0)
		focdataindex2.mCtrlp1.Theta = focdataindex2.mCtrlp1.EstTheta - focdataindex2.mCtrlp1.RealThetaComp;
	else
		focdataindex2.mCtrlp1.Theta = focdataindex2.mCtrlp1.EstTheta;
	
	//Calc. SIN COS Value
	focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta = (focdataindex2.mCtrlp1.Theta>>6);
	focdataindex5.park1.sin = Sin1024Table[focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta];
	focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta = (focdataindex2.mCtrlp1.Theta+16384);
	focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta = focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta>>6;
	focdataindex5.park1.cos = Sin1024Table[focdataindex2.mCtrlp1.sincoscalc_para.ElecTheta];
	

//        // 翻转PC0电平 20251017
        if (focdataindex2.mCtrlp1.Theta>32767) {
            GPIO_ClearOutBits(HT_GPIOC, GPIO_PIN_0);

        } else {
            GPIO_SetOutBits(HT_GPIOC, GPIO_PIN_0);

        }

	//Park
	focdataindex5.park1.Ialpha = focdataindex6.clark1.Ialpha;
	focdataindex5.park1.Ibeta = focdataindex6.clark1.Ibeta;
	
	Park(&focdataindex5.park1);

	//HALL speed controller
#ifdef HALL_CTRL
#if (SPD_CTRL_SYN_FOC == ENABLE_FUNCTION)			
		HALL_CLO_CONTROLLER();
#endif
#if (FW_EN == ENABLE_FUNCTION)	
	focdataindex2.mCtrlp1.Id_Ref = (focdataindex21.fw_para.Id_ref);
#endif
#endif

	//Current PID
	if(focdataindex2.mCtrlp1.mCtrlflag2.bits.VOL_CTRL == 1){
		focdataindex2.mCtrlp1.vd_sum = focdataindex2.mCtrlp1.Vd_Ref;
		focdataindex2.mCtrlp1.vq_sum = focdataindex2.mCtrlp1.Vq_Ref;
	}
	else 
	{
#if (FW_EN == ENABLE_FUNCTION)		
		//I limit circle
		id_ref_temp = focdataindex2.mCtrlp1.Id_Ref;
		iq_ref_temp = focdataindex2.mCtrlp1.Iq_Ref;
		if(((id_ref_temp  * id_ref_temp) + (iq_ref_temp * iq_ref_temp))> (focdataindex21.fw_para.Is_LIM*focdataindex21.fw_para.Is_LIM)){
			Iq_square_temp = (focdataindex21.fw_para.Is_LIM*focdataindex21.fw_para.Is_LIM) - (id_ref_temp  * id_ref_temp);		
			if(iq_ref_temp < 0){
				focdataindex2.mCtrlp1.Iq_Ref = Sqrt1(Iq_square_temp);
				focdataindex2.mCtrlp1.Iq_Ref = (-focdataindex2.mCtrlp1.Iq_Ref);
			}
			else{
				focdataindex2.mCtrlp1.Iq_Ref = Sqrt1(Iq_square_temp);
			}
		}
#endif		
	
#if (PID_REZ == PID_REZ_Q13)
#if(VQ_FOC==1)
		focdataindex7.pidid1.Ref = (focdataindex2.mCtrlp1.Id_Ref>>QSHIFT);
		focdataindex7.pidid1.Fdb = (focdataindex5.park1.Id>>QSHIFT);
		PI_FUNC1(&focdataindex7.pidid1);
		focdataindex2.mCtrlp1.vd_sum = (focdataindex7.pidid1.Out<<QSHIFT);
		focdataindex2.mCtrlp1.vq_sum = focdataindex2.mCtrlp1.Iq_Ref;
#else
		focdataindex8.pidiq1.Ref = (focdataindex2.mCtrlp1.Iq_Ref>>QSHIFT);
		focdataindex7.pidid1.Ref = (focdataindex2.mCtrlp1.Id_Ref>>QSHIFT);
		focdataindex8.pidiq1.Fdb = (focdataindex5.park1.Iq>>QSHIFT);
		focdataindex7.pidid1.Fdb = (focdataindex5.park1.Id>>QSHIFT);
		PI_FUNC1(&focdataindex8.pidiq1);
		PI_FUNC1(&focdataindex7.pidid1);
		focdataindex2.mCtrlp1.vd_sum = (focdataindex7.pidid1.Out<<QSHIFT);
		focdataindex2.mCtrlp1.vq_sum = (focdataindex8.pidiq1.Out<<QSHIFT);
#endif
#else
#if(VQ_FOC==1)
		focdataindex7.pidid1.Ref = (focdataindex2.mCtrlp1.Id_Ref);
		focdataindex7.pidid1.Fdb = focdataindex5.park1.Id;
		PI_FUNC1(&focdataindex7.pidid1);
		focdataindex2.mCtrlp1.vd_sum = focdataindex7.pidid1.Out;
		focdataindex2.mCtrlp1.vq_sum = focdataindex2.mCtrlp1.Iq_Ref;
#else
		focdataindex8.pidiq1.Ref = (focdataindex2.mCtrlp1.Iq_Ref);
		focdataindex7.pidid1.Ref = (focdataindex2.mCtrlp1.Id_Ref);
		focdataindex8.pidiq1.Fdb = focdataindex5.park1.Iq;
		focdataindex7.pidid1.Fdb = focdataindex5.park1.Id;
		PI_FUNC1(&focdataindex8.pidiq1);
		PI_FUNC1(&focdataindex7.pidid1);
		focdataindex2.mCtrlp1.vd_sum = focdataindex7.pidid1.Out;
		focdataindex2.mCtrlp1.vq_sum = focdataindex8.pidiq1.Out;
#endif
#endif
	
#if (VOL_DBC == ENABLE_FUNCTION)		
		//Deadband compensation
		focdataindex18.dbcomp_para.dbc_id = focdataindex5.park1.Id;
		focdataindex18.dbcomp_para.dbc_iq = focdataindex5.park1.Iq;
		focdataindex18.dbcomp_para.dbc_elec_theta = focdataindex2.mCtrlp1.Theta;
		focdataindex18.dbcomp_para.dbc_ipark_cos = focdataindex2.mCtrlp1.sincoscalc_para.COSValue;
		focdataindex18.dbcomp_para.dbc_ipark_sin = focdataindex2.mCtrlp1.sincoscalc_para.SINValue;
		DB_COMP_FUNC1(&focdataindex18.dbcomp_para);
		SINCOSCalculator(&focdataindex18.dbcomp_para.dbc_sin_cos);

		if(focdataindex2.mCtrlp1.mCtrlflag.bits.SensorMode == 1){
			if(focdataindex2.mCtrlp1.sless_state == CLOSED_LOOP){
				if((_IQabs(focdataindex2.mCtrlp1.Spd_Ref)) < focdataindex18.dbcomp_para.dbc_ref_low_spd)
						focdataindex18.dbcomp_para.dbc_verr = 0;
				else if((_IQabs(focdataindex2.mCtrlp1.Spd_Ref)) > focdataindex18.dbcomp_para.dbc_ref_high_spd)		
						focdataindex18.dbcomp_para.dbc_verr = _IQmpy((_IQabs(focdataindex2.mCtrlp1.Spd_Fbk)),focdataindex18.dbcomp_para.dbc_gain);
			}
			else{
					focdataindex18.dbcomp_para.dbc_verr = 0;
			}
		}
		else{
			if((_IQabs(focdataindex2.mCtrlp1.Spd_Ref)) < focdataindex18.dbcomp_para.dbc_ref_low_spd)
					focdataindex18.dbcomp_para.dbc_verr = 0;
			else if((_IQabs(focdataindex2.mCtrlp1.Spd_Ref)) > focdataindex18.dbcomp_para.dbc_ref_high_spd)		
					focdataindex18.dbcomp_para.dbc_verr = _IQmpy((_IQabs(focdataindex2.mCtrlp1.Spd_Fbk)),focdataindex18.dbcomp_para.dbc_gain);
		}
		DB_COMP_FUNC2(&focdataindex18.dbcomp_para);
		focdataindex2.mCtrlp1.vd_sum += (s32)(focdataindex18.dbcomp_para.dbc_vd_comp);
		focdataindex2.mCtrlp1.vq_sum += (s32)(focdataindex18.dbcomp_para.dbc_vq_comp);
#endif
#if (CUR_DCP == ENABLE_FUNCTION)
		//Current loop decouple function
		focdataindex19.decp_para.decp_id = focdataindex5.park1.Id;
		focdataindex19.decp_para.decp_iq = focdataindex5.park1.Iq;
		focdataindex19.decp_para.decp_wr = focdataindex2.mCtrlp1.Spd_Fbk;
		DECP_FUNC(&focdataindex19.decp_para);
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.SensorMode == 1){
			if(focdataindex2.mCtrlp1.sless_state != IPD){
				focdataindex2.mCtrlp1.vd_sum -= (s32)(focdataindex19.decp_para.wr_lq_iq);
				focdataindex2.mCtrlp1.vq_sum += ((s32)(focdataindex19.decp_para.wr_ld_id) + (s32)(focdataindex19.decp_para.wr_lamda));
			}	
		}
		else{
			focdataindex2.mCtrlp1.vd_sum -= (s32)(focdataindex19.decp_para.wr_lq_iq);
			focdataindex2.mCtrlp1.vq_sum += ((s32)(focdataindex19.decp_para.wr_ld_id) + (s32)(focdataindex19.decp_para.wr_lamda));
		}
#endif		
	}
	
	//DC Bus Voltage Compensation
#if (DC_RIPPLE_SUPRESS_EN == ENABLE_FUNCTION)
	focdataindex2.mCtrlp1.vd_sum_base = (focdataindex2.mCtrlp1.vd_sum * focdataindex2.mCtrlp1.VDC_Based); 
	focdataindex2.mCtrlp1.vq_sum_base = (focdataindex2.mCtrlp1.vq_sum * focdataindex2.mCtrlp1.VDC_Based);
	focdataindex2.mCtrlp1.vd_sum = HT32_DIV(focdataindex2.mCtrlp1.vd_sum_base, pu.Vdc12BitAdcLpf.i_In);
	focdataindex2.mCtrlp1.vq_sum = HT32_DIV(focdataindex2.mCtrlp1.vq_sum_base, pu.Vdc12BitAdcLpf.i_In);	
#endif
	
	//vd_sum & vq_sum limitation
#if ((VDQ_LIM_EN == ENABLE_FUNCTION) || (FW_EN == ENABLE_FUNCTION) || (VOL_DBC == ENABLE_FUNCTION) || (CUR_DCP == ENABLE_FUNCTION))
	if(focdataindex2.mCtrlp1.vq_sum > _IQ(1.0))
		focdataindex2.mCtrlp1.vq_sum = _IQ(1.0);
	else if(focdataindex2.mCtrlp1.vq_sum < _IQ(-1.0))
		focdataindex2.mCtrlp1.vq_sum = _IQ(-1.0);
	
	if(focdataindex2.mCtrlp1.vd_sum > _IQ(1.0))
		focdataindex2.mCtrlp1.vd_sum = _IQ(1.0);
	else if(focdataindex2.mCtrlp1.vd_sum < _IQ(-1.0))
		focdataindex2.mCtrlp1.vd_sum = _IQ(-1.0);
#endif
	
#if (FW_EN == ENABLE_FUNCTION)
	focdataindex21.fw_para.Vs_Fdb = Sqrt1((focdataindex2.mCtrlp1.vd_sum*focdataindex2.mCtrlp1.vd_sum) + (focdataindex2.mCtrlp1.vq_sum*focdataindex2.mCtrlp1.vq_sum));	
	FLUX_WEAK_FUNC(&focdataindex21.fw_para);
#endif
	
	//V-dq Limitation
#if (CIRCLE_LIM_EN)
	focdataindex11.iparklimit1.VdComponent = focdataindex2.mCtrlp1.vd_sum;
	focdataindex11.iparklimit1.VqComponent = focdataindex2.mCtrlp1.vq_sum;
	IPark_Limitation(&focdataindex11.iparklimit1);
	focdataindex3.invpark1.Vd = focdataindex11.iparklimit1.VdComponent; 
	focdataindex3.invpark1.Vq = focdataindex11.iparklimit1.VqComponent;
#else
#if (VQ_SQUARE_ROOT_LIM)
	focdataindex3.invpark1.Vd = focdataindex2.mCtrlp1.vd_sum; 
	focdataindex3.invpark1.Vq = focdataindex2.mCtrlp1.vq_sum;
	VS_Square_temp = (focdataindex3.invpark1.Vd*focdataindex3.invpark1.Vd) + (focdataindex3.invpark1.Vq*focdataindex3.invpark1.Vq);
	if(VS_Square_temp > (MAX_MODULE*MAX_MODULE)){//(MAX_MODULE*MAX_MODULE)
		if(focdataindex3.invpark1.Vq < 0){
			focdataindex3.invpark1.Vq = -Sqrt1((MAX_MODULE*MAX_MODULE) -(focdataindex3.invpark1.Vd*focdataindex3.invpark1.Vd));			
		}
		else{
			focdataindex3.invpark1.Vq = Sqrt1((MAX_MODULE*MAX_MODULE) -(focdataindex3.invpark1.Vd*focdataindex3.invpark1.Vd));			
		}
		focdataindex11.iparklimit1.OverCircleFlag = 1;
	}
	else{
		focdataindex11.iparklimit1.OverCircleFlag = 0;
	}
#else
	focdataindex3.invpark1.Vd = focdataindex2.mCtrlp1.vd_sum; 
	focdataindex3.invpark1.Vq = focdataindex2.mCtrlp1.vq_sum;
	VS_Square_temp = (focdataindex3.invpark1.Vd*focdataindex3.invpark1.Vd) + (focdataindex3.invpark1.Vq*focdataindex3.invpark1.Vq);
	if(VS_Square_temp > (MAX_MODULE*MAX_MODULE)){//(MAX_MODULE*MAX_MODULE)
		focdataindex11.iparklimit1.OverCircleFlag = 1;
		vq_square_target = (MAX_MODULE*MAX_MODULE) - (focdataindex3.invpark1.Vd*focdataindex3.invpark1.Vd);
		if(focdataindex3.invpark1.Vq < 0)
			vq_temp = -(focdataindex3.invpark1.Vq);
		else
			vq_temp = (focdataindex3.invpark1.Vq);
		vq_square = (focdataindex3.invpark1.Vq * focdataindex3.invpark1.Vq);
		while(vq_square > (vq_square_target)){
			vq_temp -= (_IQ(0.05));
			vq_square = (vq_temp * vq_temp);
		}
		if(focdataindex3.invpark1.Vq < 0)
			focdataindex3.invpark1.Vq = -(vq_temp);
		else
			focdataindex3.invpark1.Vq = (vq_temp);
	}
	else{
		focdataindex11.iparklimit1.OverCircleFlag = 0;
	}
#endif
#endif
	//Inverse Park
	focdataindex3.invpark1.sin = focdataindex5.park1.sin;
	focdataindex3.invpark1.cos = focdataindex5.park1.cos;
	Inv_Park(&focdataindex3.invpark1);	
	
	//Space Vector PWM
#if (OVER_MODULATION_EN == ENABLE_FUNCTION)
	focdataindex4.svpwm1.OverCircleFlag = focdataindex11.iparklimit1.OverCircleFlag;
#else
	focdataindex4.svpwm1.OverCircleFlag = 0;
#endif
	focdataindex4.svpwm1.Valpha = focdataindex3.invpark1.Valpha;
	focdataindex4.svpwm1.Vbeta = focdataindex3.invpark1.Vbeta;
#ifdef ONE_SHUNT_FOC		
	SVPWM_GEN_1SHUNT(&focdataindex4.svpwm1);
	//save SVPEM sector info.
	focdataindex2.mCtrlp1.svsec[0] = focdataindex2.mCtrlp1.svsec[1];
	focdataindex2.mCtrlp1.svsec[1] = focdataindex4.svpwm1.Sector;
#else
#if (SVM_VOL==1)
	SVPWM_VOL_2SHUNT(&focdataindex4.svpwm1);
#else
	SVPWM_GEN_2SHUNT(&focdataindex4.svpwm1);
#endif
#endif
	
	//Output PWM Signal
#ifdef ONE_SHUNT_FOC
		HT_MCTM0->CH0ACR = ((s32)(focdataindex4.svpwm1.TaonACR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
		HT_MCTM0->CH0CCR = ((s32)(focdataindex4.svpwm1.TaonCCR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
		HT_MCTM0->CH1ACR = ((s32)(focdataindex4.svpwm1.TbonACR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
		HT_MCTM0->CH1CCR = ((s32)(focdataindex4.svpwm1.TbonCCR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
		HT_MCTM0->CH2ACR = ((s32)(focdataindex4.svpwm1.TconACR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
		HT_MCTM0->CH2CCR = ((s32)(focdataindex4.svpwm1.TconCCR) *(s32)(PWM_PRESCALER)) >> QFORMAT;
#else
		if(focdataindex4.svpwm1.Mode == SVPWM7){
			//PWM duty cycle value output to MCTM0 CHxCCR Register
#if (SVM_VOL==1)			
			HT_MCTM0->CH0CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Taon_vol) *(s32)(PWM_OUT_RANGE)) >> QFORMAT);
			HT_MCTM0->CH1CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Tbon_vol) *(s32)(PWM_OUT_RANGE)) >> QFORMAT);
			HT_MCTM0->CH2CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Tcon_vol) *(s32)(PWM_OUT_RANGE)) >> QFORMAT);
			
			//Monitor Output
			focdataindex4.svpwm1.Taon = focdataindex4.svpwm1.Taon_vol;
			focdataindex4.svpwm1.Tbon = focdataindex4.svpwm1.Tbon_vol;
			focdataindex4.svpwm1.Tcon = focdataindex4.svpwm1.Tcon_vol;
			//
#else
			HT_MCTM0->CH0CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Taon-_IQ(0.5)) *(s32)(2 * PWM_OUT_RANGE)) >> QFORMAT);
			HT_MCTM0->CH1CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Tbon-_IQ(0.5)) *(s32)(2 * PWM_OUT_RANGE)) >> QFORMAT);
			HT_MCTM0->CH2CCR = PWM_HALF_DUTY + (((s32)(focdataindex4.svpwm1.Tcon-_IQ(0.5)) *(s32)(2 * PWM_OUT_RANGE)) >> QFORMAT);
#endif
		}
		else{
#if (SVM_VOL==1)	
			HT_MCTM0->CH0CCR = ((s32)(focdataindex4.svpwm1.Taon_vol) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
			HT_MCTM0->CH1CCR = ((s32)(focdataindex4.svpwm1.Tbon_vol) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
			HT_MCTM0->CH2CCR = ((s32)(focdataindex4.svpwm1.Tcon_vol) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
			
			//Monitor Output
			focdataindex4.svpwm1.Taon = focdataindex4.svpwm1.Taon_vol;
			focdataindex4.svpwm1.Tbon = focdataindex4.svpwm1.Tbon_vol;
			focdataindex4.svpwm1.Tcon = focdataindex4.svpwm1.Tcon_vol;
			//
#else
			HT_MCTM0->CH0CCR = ((s32)(focdataindex4.svpwm1.Taon) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
			HT_MCTM0->CH1CCR = ((s32)(focdataindex4.svpwm1.Tbon) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
			HT_MCTM0->CH2CCR = ((s32)(focdataindex4.svpwm1.Tcon) *(s32)(PWM_OUT_LIMIT)) >> QFORMAT;
#endif
		}
#endif
	
	//Calculate IBus value
#if (IBUS_CALC_EN == ENABLE_FUNCTION)		
	focdataindex2.mCtrlp1.IDC_Value = ((s32)(focdataindex3.invpark1.Vd) * (s32)(focdataindex5.park1.Id))>>QFORMAT;
	focdataindex2.mCtrlp1.IDC_Value += ((s32)(focdataindex3.invpark1.Vq) * (s32)(focdataindex5.park1.Iq))>>QFORMAT;
	focdataindex2.mCtrlp1.IDC_Value = ((s32)(focdataindex2.mCtrlp1.IDC_Value) * (s32)(_IQ(SQRT3_DIV2)))>>QFORMAT;
	focdataindex2.mCtrlp1.DC_Link_Current += ((s32)(focdataindex2.mCtrlp1.IDC_Value - focdataindex2.mCtrlp1.DC_Link_Current) * (s32)(focdataindex2.mCtrlp1.IDC_FGAIN))>>QFORMAT;
#endif
}
#pragma arm section code



/**********************************************
* Function Name :	BlockRotorProtection
* Description :		Lock rotor protection based on Hall FOC control 
*
**********************************************/
#if HALL_CTRL
void BlockRotorProtection(void){
	if(focdataindex2.mCtrlp1.protflag.bits.BlockErrorEN){
		if(focdataindex2.mCtrlp1.mCtrlflag.bits.CurCtrl){
			if(focdataindex2.mCtrlp1.IQ_CMD != 0){
				if(focdataindex16.hpara1.Sector == focdataindex2.mCtrlp1.HallSectorTemp){ 
					focdataindex2.mCtrlp1.BlockRotorCnt++;
				}
				else{
					focdataindex2.mCtrlp1.BlockRotorCnt = 0;
				}
				focdataindex2.mCtrlp1.HallSectorTemp = focdataindex16.hpara1.Sector;
			}
		}
		else if(focdataindex2.mCtrlp1.mCtrlflag.bits.SpdCtrl){
			if(focdataindex2.mCtrlp1.Spd_CMD != 0){
				if(focdataindex16.hpara1.Sector == focdataindex2.mCtrlp1.HallSectorTemp){
					focdataindex2.mCtrlp1.BlockRotorCnt++;
				}
				else{
					focdataindex2.mCtrlp1.BlockRotorCnt = 0;
				}
				focdataindex2.mCtrlp1.HallSectorTemp = focdataindex16.hpara1.Sector;
			}
		}
		
		if(focdataindex2.mCtrlp1.BlockRotorCnt > focdataindex2.mCtrlp1.BlockRotorCntlimit){
			focdataindex2.mCtrlp1.BlockRotorCnt = 0;	
			focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.BlockErrorFlag = 1;
		}
	}
}
#endif
/**********************************************
* Function Name :	SystemErrorDetection
* Description :		Detect OVP, UVP, OCP, OTP
*
**********************************************/
void SystemErrorDetection(void)
{
	//OVP, UVP, OCP, OTP
	pu.PuEnFlag.all = focdataindex2.mCtrlp1.protflag.all;
	pu.Do(&pu);
	
	//Get VDC & Temperature Value
	focdataindex2.mCtrlp1.DC_Link_Voltage = pu.Vdc12BitAdcLpf.o_Out;
	focdataindex2.mCtrlp1.HeatsinkTemp = pu.OTP12BitAdcLpf.o_Out;
	
	//Get Error Flag
	focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverVoltageErrorFlag = pu.ErrFlag.Bits.OverVoltageErrorFlag;
	focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.UnderVoltageErrorFlag = pu.ErrFlag.Bits.UnderVoltageErrorFlag;
	focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverCurrentErrorFlag = pu.ErrFlag.Bits.OverCurrentErrorFlag;
	focdataindex2.mCtrlp1.mCtrl_Error_flag2.bits.OverTempErrorFlag = pu.ErrFlag2.Bits.OverTempErrorFlag;
	
	if((focdataindex2.mCtrlp1.mCtrl_Error_flag.all != 0x00)||(focdataindex2.mCtrlp1.mCtrl_Error_flag2.all != 0x00)){
		focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;
		if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverCurrentErrorFlag){
			focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
		}
		else if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverVoltageErrorFlag){
			focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
			if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.ovp_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif	
			}
			else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;		
#else
				pu.PwmFree(&pu);
#endif
			}
		}
		else if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.UnderVoltageErrorFlag){
			focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
			if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.uvp_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif
			}
			else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
			}
		}
		else if(focdataindex2.mCtrlp1.mCtrl_Error_flag2.bits.OverTempErrorFlag){
			focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
			if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.otp_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif	
			}
			else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
			}
		}
	}
}

/**********************************************
* Function Name :	MotorControlStateMachine
* Description :		Motor control system state machine
*
**********************************************/
void SpeedErrFunc(void){
	if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.BlockErrorFlag){//Detect block error
		focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
		if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.blockrotor_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif	
		}
		else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
		}
	}
	else if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.HallCodeErrorFlag){//Detect hall code error
		focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
		if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.hallerr_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif	
		}
		else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
		}
	}
	else if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.UnderSpeedErrorFlag){//Detect under speed error
		focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
		if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.spderr_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif	
		}
		else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
		}
	}
	else if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.OverSpeedErrorFlag){//Detect over speed error
		focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
		if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.spderr_mech){
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmBrake(&pu);
#endif
		}
		else{
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
		}
	}
	else if(focdataindex2.mCtrlp1.mCtrl_Error_flag2.bits.BrakeErrorFlag){//Detect brake error
		focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Brake;
#else
				pu.PwmFree(&pu);
#endif
	}
}

void MotorControlStateMachine(void)
{
	switch(focdataindex2.mCtrlp1.mCtrlstate)
	{
		case MCTRL_Idle: //System Idle
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 1)
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Init;
			break;
		case MCTRL_Init: //System Init.
			//Init Function
			SysInit();
			pu.ParInit(&pu);
			focdataindex2.mCtrlp1.mCtrlstate = MCTRL_CURCALIBRATION;
			focdataindex4.svpwm1.Mode =  SVPWM_MODE;
			focdataindex12.posest_smc1.Kslf = KSLF;
			break;
		case MCTRL_CURCALIBRATION: //Current Calibration
				focdataindex2.mCtrlp1.IABUF = focdataindex15.cursamp1.IABUF;//Push current Ia ADC value to calibration buffer.
				focdataindex2.mCtrlp1.IBBUF = focdataindex15.cursamp1.IBBUF;//Push current Ib ADC value to calibration buffer.
				if(CurrentSampleAutoCal(focdataindex2.mCtrlp1.IABUF,focdataindex2.mCtrlp1.IBBUF)){
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Run;
#ifdef ONE_SHUNT_FOC
					focdataindex15.cursamp1.IAOffset = focdataindex2.mCtrlp1.IACalBUF;
					focdataindex15.cursamp1.IBOffset = focdataindex2.mCtrlp1.IACalBUF;	
					if(focdataindex2.mCtrlp1.mCtrlflag.bits.SensorMode == HALL_SENSOR){
						focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_RUN;
					}
#elif defined(TWO_SHUNT_FOC)
					focdataindex15.cursamp1.IAOffset = focdataindex2.mCtrlp1.IACalBUF;
					focdataindex15.cursamp1.IBOffset = focdataindex2.mCtrlp1.IBCalBUF;	
					pu.PwmReturn(&pu);//Enable all pwm output function.	
#else
#endif		
					focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 1; //FOC start flag set
				}
				focdataindex2.mCtrlp1.mCtrlflag2.bits.ADC_EOC = 0;
			break;
		case MCTRL_Run: //Run FOC
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0){
#ifdef ONE_SHUNT_FOC				
				/*focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;//Turn off all switches
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;*/
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_PROCESS;
				focdataindex2.mCtrlp1.Spd_CMD = 0;
				focdataindex2.mCtrlp1.IQ_CMD = 0;
#elif defined(TWO_SHUNT_FOC)
				/*focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;
				PwmFreeRun(&pu);//Turn off all switches
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;*/
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_PROCESS;
				focdataindex2.mCtrlp1.Spd_CMD = 0;
				focdataindex2.mCtrlp1.IQ_CMD = 0;
#else
				
#endif
			}		
			
			//Lock Rotor Protection & Hall Code Error(Hall Based)
#if HALL_CTRL
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.SensorMode == HALL_SENSOR){
				//Lock rotor function	
				BlockRotorProtection();
				//Setting enable flag of hall code error protection
				//Read hall code error flag
				focdataindex16.hpara1.HallErrDetEnFlag = focdataindex2.mCtrlp1.protflag.bits.HallCodeErrorEN;
				focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.HallCodeErrorFlag = focdataindex16.hpara1.HallErrFlag;
			}
#endif		
			//Speed error detection
			SpeedErrFunc();
			
			//Phase Lack check
			if(focdataindex2.mCtrlp1.mCtrl_Error_flag.bits.LackPhaseErrorFlag){
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
#ifdef EVB_65232
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;
#else
				pu.PwmFree(&pu);
#endif
			}
			break;
		case MCTRL_Fault://System Fault
			if(focdataindex2.mCtrlp1.prot_mech_ctrl.bits.mCtlrfault_always_restart != 1){//Detect always restart flag
				focdataindex2.mCtrlp1.mCtrl_fail_times++;
				if(focdataindex2.mCtrlp1.mCtrl_fail_times > focdataindex2.mCtrlp1.mCtrl_fail_times_limit){
					focdataindex2.mCtrlp1.mCtrl_fail_times = 0;
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
				}
				else{
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Dealy;
				}
			}
			else{
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault_Dealy;
			}
			break;
		case MCTRL_Fault_Dealy: //System Fault Delay
			if(++focdataindex2.mCtrlp1.restart_waiting_cnt >= focdataindex2.mCtrlp1.restart_waiting_cnt_limit){
				focdataindex2.mCtrlp1.restart_waiting_cnt = 0;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;
				if(focdataindex2.mCtrlp1.sysflag.bits.mbrake_flag){
					focdataindex2.mCtrlp1.sysflag.bits.mbrake_flag = 0;
					focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOFREE;
				}
			}
			break;
		case MCTRL_Error: //System Error
			if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 0){
				pu.PuErrFlagClear(&pu);//Clear all error flag
				
				//If Hall Control, Init Hall Variable;
#if HALL_CTRL
				InitHallPara();
#endif				
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;
				
				if(focdataindex2.mCtrlp1.sysflag.bits.mbrake_flag){
					focdataindex2.mCtrlp1.sysflag.bits.mbrake_flag = 0;
					focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOFREE;
				}
			}
			break;
		case MCTRL_Fault_Brake://			
			if(++focdataindex2.mCtrlp1.system_cnt>=2){
				focdataindex2.mCtrlp1.system_cnt = 0;
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
				focdataindex2.mCtrlp1.sysflag.bits.mbrake_flag = 1;
				if(((focdataindex2.mCtrlp1.mCtrl_Error_flag.all)&0x78) != 0){
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Error;
				}
				else{
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Fault;
				}					
			}
			break;
		case MCTRL_STOP_PROCESS:
			if(focdataindex2.mCtrlp1.sless_state == CLOSED_LOOP){
				if((_IQabs(focdataindex2.mCtrlp1.Spd_Fbk)) <= (focdataindex2.mCtrlp1.SynSpd_H)){
#ifdef ONE_SHUNT_FOC
					focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;				
					focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;//Turn off all switches
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_BRAKE;
#elif defined(TWO_SHUNT_FOC)
					focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;
					PwmDynamicBrake(&pu);
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_BRAKE;
#endif
				}
				
				if(focdataindex2.mCtrlp1.mCtrlflag.bits.MotorStart == 1){
					if((_IQabs(focdataindex2.mCtrlp1.Spd_Fbk)) >= focdataindex2.mCtrlp1.SynSpd_H){
						focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Run;				
					} 
				}
			}
			else{
#ifdef ONE_SHUNT_FOC
					focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;				
					focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_FREE;//Turn off all switches
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_BRAKE;
#elif defined(TWO_SHUNT_FOC)
					focdataindex2.mCtrlp1.mCtrlflag2.bits.FOCStart = 0;
					PwmDynamicBrake(&pu);
					focdataindex2.mCtrlp1.mCtrlstate = MCTRL_STOP_BRAKE;
#endif
			}
			break;
		case MCTRL_STOP_BRAKE:
#ifdef ONE_SHUNT_FOC
			focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOBRAKE;
			if(++focdataindex2.mCtrlp1.system_cnt >= 500){
				focdataindex2.mCtrlp1.system_cnt = 0;
				focdataindex2.mCtrlp1.pwm_ctrl_state = PWM_CTRL_IOFREE;
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;
			}
#elif defined(TWO_SHUNT_FOC)
			if(++focdataindex2.mCtrlp1.system_cnt >= 500){				
				focdataindex2.mCtrlp1.system_cnt = 0;
				PwmFreeRun(&pu);//Turn off all switches
				focdataindex2.mCtrlp1.mCtrlstate = MCTRL_Idle;
			}
#endif
			break;
	}
}

