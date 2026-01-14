#include "ProtectUnit.h"
#include "Parameter.h"

PROTECTUNIT pu = PROTECTUNIT_DEFAULTS;
void WriteCMPCRx(PROTECTUNIT *v,u32 Value,u8 CmpNum){
#ifdef EVB_65240
	switch(CmpNum){
		case 0:
			v->Hw_CMP.ptr_CMPCR[0]->CMPCRxReg.Bit.PROTECT = 0x9C3A;
			v->Hw_CMP.ptr_CMPCR[0]->CMPCRxReg.all |= Value;
		break;
		case 1:
			v->Hw_CMP.ptr_CMPCR[1]->CMPCRxReg.Bit.PROTECT = 0x9C3A;
			v->Hw_CMP.ptr_CMPCR[1]->CMPCRxReg.all |= Value;
		break;
		case 2:
			v->Hw_CMP.ptr_CMPCR[2]->CMPCRxReg.Bit.PROTECT = 0x9C3A;
			v->Hw_CMP.ptr_CMPCR[2]->CMPCRxReg.all |= Value;
		break;
	}
#elif defined(EVB_65232)
	switch(CmpNum){
		case 0:
			v->Hw_CMP.ptr_CMPCR[0]->CMPCRxReg.Bit.PROTECT = 0x9C3A;
			v->Hw_CMP.ptr_CMPCR[0]->CMPCRxReg.all |= Value;
		break;
		case 1:
			v->Hw_CMP.ptr_CMPCR[1]->CMPCRxReg.Bit.PROTECT = 0x9C3A;
			v->Hw_CMP.ptr_CMPCR[1]->CMPCRxReg.all |= Value;
		break;
	}
#else

#endif	
}

/* Function Name:ProtectUnitInit
*  Parameter    :PROTECTUNIT 
*  CMP & MCTM Break Register Config
*/
void ProtectUnitHwInit(PROTECTUNIT *v){
	CMPCRx_Reg TmpCMPCR[3];
// MCTM Deadtime Configuration
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.LOCKLV = 0; // LOCK OFF. Register write protected function disabled.
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHDTG = (u8)PWM_DEADTIME_CNT;	
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHOSSI = 1;  //When inactive, MT_CHxO / MT_CHxNO output enabled with their idle level depending on the condition of the CHxOIS and CHxOISN bits
	
#if((OCP_PrtMech == DISABLEPWM))
	// Accrodding inverter on/off signal active to config CHBRKCFR register
#if ((GD_HS_Active == ACTIVE_HIGH) && (GD_LS_Active == ACTIVE_LOW))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 0; // Channel 0 output CH0O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 1;// Channel 0 complementary output CH0NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 0; // Channel 1 output CH1O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 1;// Channel 1 complementary output CH1NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 0; // Channel 2 output CH2O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 1;// Channel 2 complementary output CH2NO = 0 after a dead time when CHMOE = 0	
#elif ((GD_HS_Active == ACTIVE_HIGH) && (GD_LS_Active == ACTIVE_HIGH))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 0; // Channel 0 output CH0O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 0;// Channel 0 complementary output CH0NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 0; // Channel 1 output CH1O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 0;// Channel 1 complementary output CH1NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 0; // Channel 2 output CH2O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 0;// Channel 2 complementary output CH2NO = 1 after a dead time when CHMOE = 0	
#elif ((GD_HS_Active == ACTIVE_LOW) && (GD_LS_Active == ACTIVE_HIGH))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 1; // Channel 0 output CH0O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 0;// Channel 0 complementary output CH0NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 1; // Channel 1 output CH1O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 0;// Channel 1 complementary output CH1NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 1; // Channel 2 output CH2O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 0;// Channel 2 complementary output CH2NO = 1 after a dead time when CHMOE = 0
#elif ((GD_HS_Active == ACTIVE_LOW) && (GD_LS_Active == ACTIVE_LOW))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 1; // Channel 0 output CH0O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 1;// Channel 0 complementary output CH0NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 1; // Channel 1 output CH1O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 1;// Channel 1 complementary output CH1NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 1; // Channel 2 output CH2O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 1;// Channel 2 complementary output CH2NO = 0 after a dead time when CHMOE = 0
#endif
#elif((OCP_PrtMech == TURNONLOWSIDESWITCH))
	// Accrodding inverter on/off signal active to config CHBRKCFR register
#if ((GD_HS_Active == ACTIVE_HIGH) && (GD_LS_Active == ACTIVE_LOW))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 0; // Channel 0 output CH0O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 0;// Channel 0 complementary output CH0NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 0; // Channel 1 output CH1O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 0;// Channel 1 complementary output CH1NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 0; // Channel 2 output CH2O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 0;// Channel 2 complementary output CH2NO = 0 after a dead time when CHMOE = 0	
#elif ((GD_HS_Active == ACTIVE_HIGH) && (GD_LS_Active == ACTIVE_HIGH))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 0; // Channel 0 output CH0O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 1;// Channel 0 complementary output CH0NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 0; // Channel 1 output CH1O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 1;// Channel 1 complementary output CH1NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 0; // Channel 2 output CH2O = 0 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 1;// Channel 2 complementary output CH2NO = 1 after a dead time when CHMOE = 0	
#elif ((GD_HS_Active == ACTIVE_LOW) && (GD_LS_Active == ACTIVE_HIGH))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 1; // Channel 0 output CH0O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 1;// Channel 0 complementary output CH0NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 1; // Channel 1 output CH1O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 1;// Channel 1 complementary output CH1NO = 1 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 1; // Channel 2 output CH2O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 1;// Channel 2 complementary output CH2NO = 1 after a dead time when CHMOE = 0
#elif ((GD_HS_Active == ACTIVE_LOW) && (GD_LS_Active == ACTIVE_LOW))
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OIS = 1; // Channel 0 output CH0O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH0OISN = 0;// Channel 0 complementary output CH0NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OIS = 1; // Channel 1 output CH1O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH1OISN = 0;// Channel 1 complementary output CH1NO = 0 after a dead time when CHMOE = 0
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OIS = 1; // Channel 2 output CH2O = 1 after a dead time when CHMOE = 0 
	v->Hw_MCTM.ptr_CHBRKCFR->CHBRKCFRReg.Bit.CH2OISN = 0;// Channel 2 complementary output CH2NO = 0 after a dead time when CHMOE = 0
#endif
#endif

#ifdef EVB_65232
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0P = 1;   // Break 0 input active high
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1E = 0;   // Break 1 input is disabled
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1P = 0;   // Break 1 input active low
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0FN = 0;  // No filtered
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0FF = 0;  // fSAMPLING = fDTS
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1FN = 0;  // No filtered
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1FF = 0;  // fSAMPLING = fDTS
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.GFSEL = 1;  // Break input deglitch filter
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHAOE = 0;  // CHMOE can be set only by software
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0CMP0 = 1; //Break0 input source connect to CMP0OUT 
#elif defined(EVB_65240)
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0P = 1;   // Break 0 input active high
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1E = 0;   // Break 1 input is disabled
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1P = 0;   // Break 1 input active low
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0FN = 0;  // No filtered
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0FF = 0;  // fSAMPLING = fDTS
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1FN = 0;  // No filtered
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK1FF = 0;  // fSAMPLING = fDTS
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.GFSEL = 0;  // Break No input deglitch filter
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHAOE = 0;  // CHMOE can be set only by software
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0FN = 0;  // Break 0 no  digital filter  
#else
#endif

// Protect Unit MCTM Interface Configuration
#if((OCP_SW == ENABLE_FUNCTION))
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E = 1;   // Break 0 inputs is enabled
#else
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E = 0;   // Break 0 inputs is disable	
#endif	

// Protect Unit CMP Interface Configuration
#ifdef EVB_65240
#if((CMP_INPUT_SEL == EXT_CMPXN))         // External ref. 
	TmpCMPCR[0].CMPCRxReg.Bit.CVREN = 0;    // Disable 6-bit scaler for comparator voltage reference
	TmpCMPCR[0].CMPCRxReg.Bit.CVROE = 0;    // Disable 6-bit scaler output to CMP0N pin
	TmpCMPCR[0].CMPCRxReg.Bit.CMPINSEL = 2; // Comparator0 external CMPnN pin is selected 
	v->Hw_CMP.ptr_CVRVALR[0]->CVRVALRxReg.Bit.CVRVAL = DAC_Level;// Setup the level of comparator voltage reference
	TmpCMPCR[1].CMPCRxReg.Bit.CVREN = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.CVROE = 0;                  
	TmpCMPCR[2].CMPCRxReg.Bit.CVREN = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.CVROE = 0; 
#elif((CMP_INPUT_SEL == INT_DAC))         // Internal DAC ref.
	TmpCMPCR[0].CMPCRxReg.Bit.CVREN = 1;    // Enable 6-bit scaler for comparator voltage reference
	TmpCMPCR[0].CMPCRxReg.Bit.CVROE = 1;    // Enable 6-bit scaler output to CMP0N pin
	TmpCMPCR[0].CMPCRxReg.Bit.CMPINSEL = 1; // Comparator0 internal 6-bit reference voltage scaler output is selected
	v->Hw_CMP.ptr_CVRVALR[0]->CVRVALRxReg.Bit.CVRVAL = DAC_Level;// Setup the level of comparator voltage reference
	TmpCMPCR[1].CMPCRxReg.Bit.CVREN = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.CVROE = 0;                  
	TmpCMPCR[2].CMPCRxReg.Bit.CVREN = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.CVROE = 0;          
#endif
	TmpCMPCR[1].CMPCRxReg.Bit.CMPINSEL = 2;  // Comparator1 Negative Input Selection is Comparator 0 negative input, CMP0N, is selected
	TmpCMPCR[2].CMPCRxReg.Bit.CMPINSEL = 2;  // Comparator2 Negative Input Selection is Comparator 0 negative input, CMP0N, is selected

	TmpCMPCR[0].CMPCRxReg.Bit.CMPWPEN = 0;   // Disable comparator wakeup
	TmpCMPCR[0].CMPCRxReg.Bit.SYNCSEL = 0;   // Synchronous signal of comparator output is not selected
	TmpCMPCR[0].CMPCRxReg.Bit.CMPPOL = 0;    // Comparator output is not inverted
	TmpCMPCR[0].CMPCRxReg.Bit.CMPOSEL = 5;   // Comparator Output Selection: MCTM break input 0
	TmpCMPCR[0].CMPCRxReg.Bit.CMPHM = 0;     // Low hysteresis mode
	TmpCMPCR[0].CMPCRxReg.Bit.CMPSM = 1;     // High speed mode
	TmpCMPCR[0].CMPCRxReg.Bit.CMPEN = 1;     // Enable Comparator
	
	TmpCMPCR[1].CMPCRxReg.Bit.CMPWPEN = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.SYNCSEL = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.CMPPOL = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.CMPOSEL = 5;
	TmpCMPCR[1].CMPCRxReg.Bit.CMPHM = 0;
	TmpCMPCR[1].CMPCRxReg.Bit.CMPSM = 1;
	TmpCMPCR[1].CMPCRxReg.Bit.CMPEN = 1;
	
	TmpCMPCR[2].CMPCRxReg.Bit.CMPWPEN = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.SYNCSEL = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.CMPPOL = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.CMPOSEL = 5;
	TmpCMPCR[2].CMPCRxReg.Bit.CMPHM = 0;
	TmpCMPCR[2].CMPCRxReg.Bit.CMPSM = 1;
	TmpCMPCR[2].CMPCRxReg.Bit.CMPEN = 1;
	
	WriteCMPCRx(v,TmpCMPCR[0].CMPCRxReg.all,0);
	WriteCMPCRx(v,TmpCMPCR[1].CMPCRxReg.all,1);
	WriteCMPCRx(v,TmpCMPCR[2].CMPCRxReg.all,2);

	v->Hw_CMP.ptr_CMPCI[0]->CMPCIxReg.Bit.CMPIPSEL = 0;  // Comparator external CMPnP pin is selected
	v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRDEN = 1; // Enable comparator output rising edge detection
	
	v->Hw_CMP.ptr_CMPCI[1]->CMPCIxReg.Bit.CMPIPSEL = 0; 
	v->Hw_CMP.ptr_CMPTFR[1]->CMPTFRxReg.Bit.CMPRDEN = 1;
	
	v->Hw_CMP.ptr_CMPCI[2]->CMPCIxReg.Bit.CMPIPSEL = 0; 
	v->Hw_CMP.ptr_CMPTFR[2]->CMPTFRxReg.Bit.CMPRDEN = 1;
#elif defined(EVB_65232)
#if((CMP_INPUT_SEL == EXT_CMPXN))         // External ref. 
	TmpCMPCR[0].CMPCRxReg.Bit.CVREN = 0;    // Disable 8-bit scaler for comparator voltage reference
	TmpCMPCR[0].CMPCRxReg.Bit.CVROE = 0;    // Disable 8-bit scaler output to CMP0N pin
	TmpCMPCR[0].CMPCRxReg.Bit.CMPINSEL = 2; // Comparator0 external CMPnN pin is selected 
#elif((CMP_INPUT_SEL == INT_DAC))         // Internal DAC ref.
	TmpCMPCR[0].CMPCRxReg.Bit.CVREN = 1;    // Enable 8-bit scaler for comparator voltage reference
	TmpCMPCR[0].CMPCRxReg.Bit.CVROE = 0;    // Disable 8-bit scaler output to CMP0N pin
	TmpCMPCR[0].CMPCRxReg.Bit.CMPINSEL = 1; // Comparator0 internal 8-bit reference voltage scaler output is selected
#endif
	v->Hw_CMP.ptr_CVRVALR[0]->CVRVALRxReg.Bit.CVRVAL = DAC_Level;// Setup the level of comparator voltage reference     
	TmpCMPCR[0].CMPCRxReg.Bit.CMPWPEN = 0;   // Disable comparator wakeup
	TmpCMPCR[0].CMPCRxReg.Bit.SYNCSEL = 0;   // Synchronous signal of comparator output is not selected
	TmpCMPCR[0].CMPCRxReg.Bit.CMPPOL = 0;    // Comparator output is not inverted
	TmpCMPCR[0].CMPCRxReg.Bit.CMPOSEL = 5;   // Comparator Output Selection: MCTM break input 0
	TmpCMPCR[0].CMPCRxReg.Bit.CMPHM = 3;     // High hysteresis mode
	TmpCMPCR[0].CMPCRxReg.Bit.CMPSM = 1;     // High speed mode
	TmpCMPCR[0].CMPCRxReg.Bit.CMPEN = 1;     // Enable Comparator
	WriteCMPCRx(v,TmpCMPCR[0].CMPCRxReg.all,0);
	v->Hw_CMP.ptr_CMPCI[0]->CMPCIxReg.Bit.CMPIPSEL = 3;  // Comparator positive input is internal OPA output(OPAO)
	v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRDEN = 1; // Enable comparator output rising edge detection
#else

#endif
}
/* Function Name:ProtectUnitParInit
*  Parameter    :PROTECTUNIT
*  Result       :Init Sub-Object & main Object Variable.
*/
void ProtectUnitParInit(PROTECTUNIT *v){
	// Sub Module Of Protect Unit Init.
	v->Vdc12BitAdcLpf.Init(&v->Vdc12BitAdcLpf);
	v->OTP12BitAdcLpf.Init(&v->OTP12BitAdcLpf);
	// Main Module Variable Init.
	v->v_VoltageSetUpCounter = 0;
}
/* Function Name:InitLpf12BitAdc
*  Parameter    :LPF12BitAdc
*  Result       :Init LPF Variable
*/
void InitLpf12BitAdc(LPF12BitAdc *v){
	v->par_Gain = def_ProtectUnit12BitAdcLpfGain_S16Q8;
	v->v_IncIn = 0;
	v->v_IncOut = 0;
}
/* Function Name:DoLpf12BitAdc
*  Parameter    :LPF12BitAdc
*  Result       :LPF Process
*/
void DoLpf12BitAdc(LPF12BitAdc *v){
	s16 Err_s16;
	s32 TmpOut_s32;
	Err_s16 = (s16)v->v_IncIn - v->v_IncOut;
	TmpOut_s32 = v->v_IncOut + (((s32)Err_s16 * v->par_Gain) >> 8);
	v->o_Out = (s16)TmpOut_s32;
	v->v_IncOut = v->o_Out;
	v->v_IncIn = (s16)v->i_In;
}
/* Function Name:OverVoltageProtect
*  Parameter    :FOC_DATA_INDEX2
*  Result       :MOTOR_CTRL_ERROR_FLAG(Over Voltage Flag)
*/
void OverTemperatureProtect(PROTECTUNIT *v){
	if(v->OTP12BitAdcLpf.o_Out > OTP_DIGITAL_Max){
		v->ErrFlag2.Bits.OverTempErrorFlag = 1;
	}
}
/* Function Name:OverVoltageProtect
*  Parameter    :FOC_DATA_INDEX2
*  Result       :MOTOR_CTRL_ERROR_FLAG(Over Voltage Flag)
*/
u16 VdcMax;
u16 VdcMin;
void OverVoltageProtect(PROTECTUNIT *v){
	VdcMax = VDCBus_Max_Digital;
	if(v->Vdc12BitAdcLpf.o_Out > VDCBus_Max_Digital){
		v->ErrFlag.Bits.OverVoltageErrorFlag = 1;
	}
}
/* Function Name:UnderVoltageProtect
*  Parameter    :FOC_DATA_INDEX2
*  Result       :MOTOR_CTRL_ERROR_FLAG(Under Voltage Flag)
*/
void UnderVoltageProtect(PROTECTUNIT *v){
	VdcMin = VDCBus_Min_Digital;
	if(v->Vdc12BitAdcLpf.o_Out < VDCBus_Min_Digital){
		v->ErrFlag.Bits.UnderVoltageErrorFlag = 1;
	}
}
/* Function Name:OverCurrentProtect
*  Parameter    :PROTECTUNIT
*  Result       :MOTOR_CTRL_ERROR_FLAG(Over Current Flag)
*/
void OCPErroFlagSetting(PROTECTUNIT *v){
#ifdef EVB_65240
	if(v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF || v->Hw_CMP.ptr_CMPTFR[1]->CMPTFRxReg.Bit.CMPRF || v->Hw_CMP.ptr_CMPTFR[2]->CMPTFRxReg.Bit.CMPRF){
		v->ErrFlag.Bits.OverCurrentErrorFlag = 1;
	}
#elif defined(EVB_65232)
	/*if((v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF) || (v->Hw_CMP.ptr_CMPCR[0]->CMPCRxReg.Bit.CMPSTS)){
		v->ErrFlag.Bits.OverCurrentErrorFlag = 1;
	}*/
	if((HT_MCTM0 -> INTSR &= 0x00000800)){
		v->ErrFlag.Bits.OverCurrentErrorFlag = 1;
	}
#else
#endif
}
/* Function Name:ProtectUnitProcess
*  Parameter    :PROTECTUNIT
*  Result       :Main Protect Process Operation
*/
void ProtectUnitProcess(PROTECTUNIT *v){
	// Digital Motor Temprature Low Pass Filter Process
	v->OTP12BitAdcLpf.Do(&v->OTP12BitAdcLpf);
	// Digital Vdcbus Low Pass Filter Process  
	v->Vdc12BitAdcLpf.Do(&v->Vdc12BitAdcLpf);
	//Over || Under Voltage Error Flag Setting Process
	if(v->PuEnFlag.Bits.OverVoltageErrorEN){
		OverVoltageProtect(v);
	}
	if(v->PuEnFlag.Bits.UnderVoltageErrorEN){
		if(v->v_VoltageSetUpCounter < def_VoltageStartUpTimeNumber){
			v->v_VoltageSetUpCounter ++;
		}
		else{
			UnderVoltageProtect(v);
		}
	}
	// Motor Over Temperature Error Flag Setting Process
	if(v->PuEnFlag.Bits.OverTempErrorEN){
		OverTemperatureProtect(v);
	}
	//Motor over current protection Process
	if(v->PuEnFlag.Bits.OverCurrentErrorEN){
		if(v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E == 0){
			HT_MCTM0 -> INTSR &= 0xFFFFE7FF; 				//Clear BRK0IF	
#ifdef EVB_65240
			v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator0 Output Rising Edge Flag
			v->Hw_CMP.ptr_CMPTFR[1]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator1 Output Rising Edge Flag
			v->Hw_CMP.ptr_CMPTFR[2]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator2 Output Rising Edge Flag
#elif defined(EVB_65232)
			v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator0 Output Rising Edge Flag
#else
			
#endif
			v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E = 1;   // Break 0 inputs enable
		}	
		OCPErroFlagSetting(v);
	}
	else{
		if(v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E == 1){
			v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.BK0E = 0;   // Break 0 inputs disable
		}	
	}
}
/* Function Name:PwmFreeRun
*  Parameter    :PROTECTUNIT
*  Result       :Pwm Free Run Process
*/
void PwmFreeRun(PROTECTUNIT *v){
#ifdef EVB_65232
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHMOE = 0;
	HT_MCTM0->CH0ACR = ITSAMP_DUTY + ITSAMP_DUTY;
	HT_MCTM0->CH0CCR = 0;
	HT_MCTM0->CH1ACR = ITSAMP_DUTY;
	HT_MCTM0->CH1CCR = ITSAMP_DUTY;
	HT_MCTM0->CH2ACR = 0;
	HT_MCTM0->CH2CCR = ITSAMP_DUTY + ITSAMP_DUTY;
	HT_MCTM0->CH3ACR = 1;
	HT_MCTM0->CH3CCR = PWM_PRESCALER>>1;
#ifdef EVB_65532
	HT_AFIO->GPACFGR[1] |= 0x44000000; //PA14(PWM_CB),PA15(PWM_CT),Out:AF4
	HT_AFIO->GPBCFGR[0] |= 0x00000044; //PB0(PWM_BB),PB1(PWM_BT),Out:AF4
	HT_AFIO->GPCCFGR[1] |= 0x00000044; //PC8(PWM_AB),PC9(PWM_AT),Out:AF4
#else
	HT_AFIO->GPACFGR[1] |= 0x44000000; //PA14(PWM_CB),PA15(PWM_CT),AFIO:AF4
	HT_AFIO->GPBCFGR[0] |= 0x00004444; //PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),AFIO:AF4
#endif
#elif defined(EVB_65240)
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH0E = 1; 
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH0NE = 0;//disbale channel 0n
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH1E = 1; 
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH1NE = 0;//disbale channel 1n
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH2E = 1; 
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH2NE = 0;//disbale channel 2n
	// Force to inactive mode		
	// |CHxOM3|CHxOM2|CHxOM1|CHxOM0| = 0100b, PWM output level is inactive 	
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel0 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel1 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel2 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	//Clear CHxCCR
	HT_MCTM0->CH0CCR = 0;
	HT_MCTM0->CH1CCR = 0;
	HT_MCTM0->CH2CCR = 0;
#else

#endif
}
/* Function Name:PwmBrake
*  Parameter    :PROTECTUNIT
*  Result       :Pwm Break Process
*/
void PwmDynamicBrake(PROTECTUNIT *v){
#ifdef EVB_65240
	//Force to inactive mode		
	//|CHxOM3|CHxOM2|CHxOM1|CHxOM0| = 0100b, PWM output level is inactive 	
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel0 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel1 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel2 into inactive mode
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM1 = 0;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM3 = 0;
#elif defined(EVB_65232)
#ifdef EVB_65532
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
	HT_GPIOB->DIRCR |=  0x0002; //PB1, OUT
	HT_GPIOB->RR = 0x0002; //PB1, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	
	HT_GPIOC->DIRCR |=  0x0100; //PC8, OUT
	HT_GPIOC->RR = 0x0100; //PC8, Clear
	HT_GPIOB->DIRCR |=  0x0001; //PB0, OUT
	HT_GPIOB->RR = 0x0001; //PB0, Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
	
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFFFF00; //PB0(PWM_BB),PB1(PWM_BT),Out:AF0
	HT_AFIO->GPCCFGR[1] &= 0xFFFFFF00; //PC8(PWM_AB),PC9(PWM_AT),Out:AF0
#else
	//PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT), PA14(PWM_CB), PA15(PWM_CT).
	//I/O mode: high side turn off, low side turn on
#if ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 SET
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, SET
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 SET
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, SET
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#else
#endif
}
/* Function Name:PwmReturnNormal
*  Parameter    :PROTECTUNIT
*  Result       :Pwm Return To Mode1 and Channel Output Enable.
*/
void PwmReturnNormal(PROTECTUNIT *v){
#ifdef EVB_65232
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHMOE = 1;
#ifdef EVB_65532
	HT_AFIO->GPACFGR[1] |= 0x44000000; //PA14(PWM_CB),PA15(PWM_CT),Out:AF4
	HT_AFIO->GPBCFGR[0] |= 0x00000044; //PB0(PWM_BB),PB1(PWM_BT),Out:AF4
	HT_AFIO->GPCCFGR[1] |= 0x00000044; //PC8(PWM_AB),PC9(PWM_AT),Out:AF4
#else
	HT_AFIO->GPACFGR[1] |= 0x44000000; //PA14(PWM_CB),PA15(PWM_CT),AFIO:AF4
	HT_AFIO->GPBCFGR[0] |= 0x00004444; //PB0(PWM_BB),PB1(PWM_BT),PB2(PWM_AB),PB3(PWM_AT),AFIO:AF4
#endif
#elif defined(EVB_65240)
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH0E = 1; //Enbale channel 0
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH0NE = 1;
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH1E = 1; //Enbale channel 1
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH1NE = 1;
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH2E = 1; //Enbale channel 2
	v->Hw_MCTM.ptr_CHCTR->CHCTRReg.Bit.CH2NE = 1;
	
		// |CHxOM3|CHxOM2|CHxOM1|CHxOM0| = 0100b, PWM output level is inactive 	
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel0 into Pwm mode1
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM1 = 1;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[0]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel1 into Pwm mode1
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM1 = 1;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[1]->CHxOCFRReg.Bit.CHxOM3 = 0;
	
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM0 = 0;// force channel2 into iPwm mode1
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM1 = 1;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM2 = 1;
	v->Hw_MCTM.ptr_CHOCFR[2]->CHxOCFRReg.Bit.CHxOM3 = 0;	
	
	v->Hw_MCTM.ptr_CHBRKCTR->CHBRKCTRReg.Bit.CHMOE = 1; // PWM Normal Run Enable.
#else

#endif
}

/* Function Name:IO_FREE
*  Parameter    :
*  Result       :I/O output inactive
*/
void IO_FREE(void){
#ifdef EVB_65232
#ifdef EVB_65532
	//High Side
	HT_GPIOC->DIRCR |=  0x0200; //PC9, OUT
	HT_GPIOC->RR = 0x0200; //PC9, Clear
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
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#elif ((GD_HS_Active == ACTIVE_HIGH) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->RR = 0x000A; //PB1,PB3, Clear
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->RR = 0x8000; //PA15, Clear
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_HIGH))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->RR = 0x0005; //PB0,PB2 Clear
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->RR = 0x4000; //PA14, Clear
#elif ((GD_HS_Active == ACTIVE_LOW) &&(GD_LS_Active == ACTIVE_LOW))
	//High Side
	HT_GPIOB->DIRCR |=  0x000A; //PB1,PB3, OUT
	HT_GPIOB->SRR = 0x000A; //PB1,PB3, Set
	HT_GPIOA->DIRCR |=  0x8000; //PA15, OUT
	HT_GPIOA->SRR = 0x8000; //PA15, Set
	//Low Side
	HT_GPIOB->DIRCR |=  0x0005; //PB0,PB2 OUT
	HT_GPIOB->SRR = 0x0005; //PB0,PB2 Set
	HT_GPIOA->DIRCR |=  0x4000; //PA14, OUT
	HT_GPIOA->SRR = 0x4000; //PA14, Set
#endif
	HT_AFIO->GPACFGR[1] &= 0x00FFFFFF; //PA14(PWM_CB),PA15(PWM_CT),Out:AF0
	HT_AFIO->GPBCFGR[0] &= 0xFFFF0000; //PB2(PWM_AB), PB3(PWM_AT), PB0(PWM_BB), PB1(PWM_BT),Out:AF0
#endif
#endif
}

/* Function Name:PwmFlagClear
*  Parameter    :PROTECTUNIT
*  Result       :Protect Unit Error Flag and Comparator Output Rising Edge Flag will be cleared
*/
void PwmFlagClear(PROTECTUNIT *v){
#ifdef EVB_65240
	v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator0 Output Rising Edge Flag
	v->Hw_CMP.ptr_CMPTFR[1]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator1 Output Rising Edge Flag
	v->Hw_CMP.ptr_CMPTFR[2]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator2 Output Rising Edge Flag
#elif defined(EVB_65232)
	v->Hw_CMP.ptr_CMPTFR[0]->CMPTFRxReg.Bit.CMPRF = 1; // clear Comparator0 Output Rising Edge Flag
#endif
	v->ErrFlag.all = 0;								// clear Error flag
	v->ErrFlag2.all = 0;							// clear Error flag2
	HT_MCTM0 -> INTSR &= 0xFFFFE7FF; 				//Clear BRK0IF	
}
