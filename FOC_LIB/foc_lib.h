#ifndef _FOC_LIB_H_
#define _FOC_LIB_H_

#include "ht32f5xxxx_01.h"
#include "Hallbase.h"
#include "Parameter.h"
#include "ProtectUnit.h"

#define CIRCLE_LIM_EN 0
#define VQ_SQUARE_ROOT_LIM 1
#define SVM_VOL 0
#define VDQ_LIM_EN 0
#define IBUS_CALC_EN 1
#define VQ_FOC 0 //*****Note:If VQ_FOC set 1, the parameters IF_STARTUP_EN, SLESS_IALIGN in UserPara.h should be DISABLE_FUNCTION*****

/*
*SVPWM
*Input:Valpha Vbeta;
*Output:Taon Tbon Tcon;
*/
typedef struct{
	s16 Valpha;
	s16 Vbeta;
	u16 Taon;
	u16 Tbon;
	u16 Tcon;
	s16 TSAMP;
	u8 	Sector;
	u8 	Mode;
	s16 Vrx;
	s16 Vry;
	s16 Vrz;
	s16 sv1;
	s16 sv2;
	u16 TaonCCR;
	u16 TaonACR;
	u16 TbonCCR;
	u16 TbonACR;
	u16 TconCCR;
	u16 TconACR;
	u8 OverCircleFlag;
	s32 Taon_vol;
	s32 Tbon_vol;
	s32 Tcon_vol;
	u32 Sector_DET_CNT;
	u32 Sector_DET_CNT_LOW_LIM;
	u8 Last_Sector;
}SVPWM_PARA;

/*
*IPARK
*Input:Vd, Vq, sin, cos;
*Output:Valpha, Vbeta;
*/
typedef struct{
	s16 Vd;
	s16 Vq;
	s16 Valpha;
	s16 Vbeta;
	s16 sin;
	s16 cos;
}INVPARK_PARA;

//Clark
typedef struct{
	s16 Ia;
	s16 Ib;
	s16 Ic;
	s16 Ialpha;
	s16 Ibeta;
}CLARK_PARA;

//Park
typedef struct{
	s16 Id;
	s16 Iq;
	s16 Ialpha;
	s16 Ibeta;
	s16 sin;
	s16 cos;
}PARK_PARA;

//Inverse Park Limitation
typedef struct{	
	s16 VdComponent;
	s16 VqComponent;
	u8 OverCircleFlag;
}IPARKLIMTI_PARA;


//Current Sample
typedef struct{
	s16 IABUF;
	s16 IBBUF;
	s16 IAOffset;
	s16 IBOffset;
	s16 Ia;
	s16 Ib;
	s16 Ic;
	s16 I_SAMPK;
	u8	sector;
}CURSAMP_PARA;

//PID Control
typedef struct{
	s32 Ref;
  s32 Fdb;
  s32 Err;
  s32 Kp;
  s32 Up;
  s32 Ui;
  s32 Ud;
  s32 OutPresat;
  s32 OutMax;
  s32 OutMin;
  s32 Out;
  s32 SatErr;
  s32 Ki;
  s32 Kc;
  s32 Kd;
  s32 Up1;
	s32 Integral_OutMax;
	s32 Integral_OutMin;
}PID_PARA;

//Sensorless sliding mode observer
typedef struct{
	unsigned char SPD_CALC_FLAG:1;
	unsigned char KSLF_AutoCALC_FLAG:1;
	unsigned char GSMOPOS_AutoCALC_FLAG:1;
	unsigned char S2C_Check_FLAG:1;
	unsigned char CON2CLO_Check_FLAG:1;
	unsigned char Reverse:3;
}POSEST_SMC_FLAG_BIT;

typedef union
{
    POSEST_SMC_FLAG_BIT bits;
    unsigned char all;
}POSEST_SMC_FLAG;

typedef struct {
	// Sliding Mode Controller parameter
	s16 Kslide;
	s16 MaxErr;
	s16 Kslf;

	s16 Fsmopos;
	s16 Gsmopos;

	// Sliding Mode Control output
	s16 Zalpha;
	s16 Zbeta;

	// estimation parameter
	s16 EstIalpha;
	s16 EstIbeta;
	s16 Ealpha;
	s16 Ebeta;
	s16 Ealphaf;
	s16 Ebetaf;
	u16 EstTheta;
	u16 PreEstTheta;
	s16 dtheta;
	s16 filter_dtheta;
	s16 Spd_fbk;
	s16 dtheta_wma;
	s16 SpdGain1;
	s16 SpdGain2;

	//Real Ialpha & Valpha
	s16 Valpha;
	s16 Vbeta;
	s16 Ialpha;
	s16 Ibeta;
	
	//KSLF Adaptive
	s16 Kslf_Gain;
	s16 Kslf_Offset;
	
	//Motor DIR
	u8 MOTOR_DIR;
	
	//Speed Calc. Related
	POSEST_SMC_FLAG posest_flag;
	u8 spd_calc_cnt;
	u8 spd_calc_cnt_limit;
	s32 filter_dtheta_temp;
	s32 SpdGain_temp;
	
	//Auto Calc. GSMOPOS Gain
	s32 Gsmopos_gain1;
	s32 reverse0;
	s16 VBus_value;
	s16 VBus_value_f;
	
	//Reverse
	s16 filter_dtheta_output;

	//Connect to Closed_Loop related Parameters
	u16 con2clo_theta_buf;
	u16 con2clo_theta_target;
	s16 con2clo_theta_diff;
	u16 con2clo_theta_diff2;
	s16 con2clo_theta_thres;
	s16 con2clo_theta_ramp;
	s16 con2clo_delta_theta;
	s16 con2clo_dtheta_wma;
	s16 nonlinear_conn_theta_err_gain;
	s16 nonlinear_conn_delta_theta_gain;
	s16 reverse1;
	s32 con2clo_gain1;
	s32 con2clo_gain2;
	s32 theta_diff_buf;
	u32 con2clo_cnt;
	u32 con2clo_period;
	s32 con2clo_fdtheta;
	
	//Acceleration check
	s16 delta_dtheta_thr;
	u16 PreEstTheta2;
	
	//
	s32 inv_maxerr;
	u8 observer_shift_gain;
}POSEST_SMC_PARA;

//Sensorless real position observer
typedef struct{
	unsigned char SPD_CALC_FLAG:1;
	unsigned char SPD_CHK_FLAG:1;
	unsigned char Reverse:6;
}RPO_FLAG_BIT;

typedef union
{
    RPO_FLAG_BIT bits;
    unsigned char all;
}RPO_FLAG;

typedef struct{
	s16 Ealphaf;
	s16 Ebetaf;
	s16 EstIalpha;
	s16 EstIbeta;
	s16 bemf_filter_weight;
	u16 EstTheta;
	u16 PreEstTheta;
	s16 dtheta;
	s16 dtheta_wma;
	s16 Spd_fbk;
	u8 spd_calc_cnt;
	u8 spd_calc_cnt_limit;
	u8 MOTOR_DIR;
	RPO_FLAG rpo_flag;
	s32 filter_dtheta_temp;
	s32 SpdGain_temp;
	//Acceleration check
	s16 delta_dtheta_thr;
	u16 PreEstTheta2;
}RPO_PARA;

typedef enum{
	IF_Init = 0,
	IF_Startup = 1,
	IF_SynDelay = 2,
	IF_IFEND = 3
}IFSTART_STATE;

typedef enum{
	IF_Startup_State1 = 1,
	IF_Startup_State2 = 2,
	IF_Startup_State3 = 3,
	IF_Startup_State4 = 4,
	IF_Startup_State5 = 5
}IFSTARTUP_STATE;

typedef enum{
	IFADV_NORMAL = 0,
	IFADV_DETECT = 1,
	IFADV_NORMAL2 = 2,
	IFADV_END = 3
}IFADV_STATE;

typedef struct {
	IFSTART_STATE IFstate;
	IFSTARTUP_STATE IFstartupstate;
	u8 IFcmddir;
	IFADV_STATE IFADVstate;
	s16 init_cur;
	
	//IF Startup Output: iq & Elec. theta
	s16 isq_ref;	
	u16 elec_theta;
	//IF 5 Stage Synchrnization Delta Theta
	u16 Syn_delta_theta1;
	u16 Syn_delta_theta2;	
	u16 Syn_delta_theta3;	
	u16 Syn_delta_theta4;	
	u16 Syn_delta_theta5;	
	u16 Syn_delta_theta;
	//IF 5 Stage Start up Current
	s16 Startup_cur1;
	s16 Startup_cur2;
	s16 Startup_cur3;
	s16 Startup_cur4;
	s16 Startup_cur5;
	s16 Startup_cur;
	//
	u8 IF_ADV_FUNC_END_FLAG;
	u8 IF_ADV_FUNC_END_FLAG2;
	//
	//IF 5 Stage Synchrnization Delta Theta Step
	u32 delta_theta_step1;
	u32 delta_theta_step2;
	u32 delta_theta_step3;
	u32 delta_theta_step4;
	u32 delta_theta_step5;
	s32 delta_theta_step;
	s32 delta_theta;
	//IF 5 Stage Start up Current Step
	s32 IStart_Step1;
	s32 IStart_Step2;
	s32 IStart_Step3;
	s32 IStart_Step4;
	s32 IStart_Step5;
	s32 IStart_Step;
	s32 isq_ref_buf;
	//IF 5 Stage Duration
	u32 Startup_duration1;
	u32 Startup_duration2;
	u32 Startup_duration3;
	u32 Startup_duration4;
	u32 Startup_duration5;
	u32 Startup_duration_limit;
	u32 Startup_duration_cnt;
	//IF Final Synchrnization Delay Time
	u32 Syndelay_cnt;
	u32 Syn_delay_Time;	
	s32 init_delta_theta;
	//Advanced Start-up
	u32 IFADV_duration_cnt;
	u32 IFADV_normal_time;
	u32 IFADV_normal2_time;//
	u32 IFADV_detect_time;
	s32 IFADV_delta_theta_acc;
	s32 IFADV_delta_theta_acc_thr;
	s16 IFADV_delta_theta;
	s16 IFADV_delta_theta_thr;
	u16 IFADV_smo_theta;
	u16 IFADV_last_smo_theta;
	u16 IFADV_startup_delta_theta;//
	s16 IFADV_startup_cur;//
	s32 IFADV_last_delta_theta_acc;
	s32 IFADV_startup_cur_step;//
	s32 IFADV_startup_cur_step_acc;//
	s16 IFADV_daxis_current;//
	s16 IFADV_det_delta_theta_thr;
	s32 IFADV_delta_theta_acc2;
}IF_START_PARA;

typedef struct{
	u16 AlignPos;
	s16 AlignCur;
	s16 Align_vol_duty;
	u32 Align_Cnt;
	u32 Align_time;
	u32 Align_time2;
	u16 AlignPos2;
	s16 AlignCur2;
	s16 Align_vol_duty2;	
}ALIGNMENT_PARA;

typedef struct{
	u16 ElecTheta;
	s16 SINValue;
	s16 COSValue;
}SINCOSCALC_PARA;

typedef struct{
	s32 K_ThetaCOMP1;
	s32 K_ThetaCOMP2;
	s32 K_ThetaCOMP3;
	s32 K_ThetaCOMP4;
	s32 K_ThetaCOMP5;
	s32 K_ThetaCOMP6;
	s32 K_ThetaCOMP7;
	s32 K_ThetaCOMP8;
	s16 SpdSec1;
	s16 SpdSec2;
	s16 SpdSec3;
	s16 SpdSec4;
	s16 SpdSec5;
	s16 SpdSec6;
	s16 SpdSec7;
	s16 SpdSec8;
	u16 ThetaComp1Max;
	u16 ThetaComp2Max;
	u16 ThetaComp3Max;
	u16 ThetaComp4Max;
	u16 ThetaComp5Max;
	u16 ThetaComp6Max;
	u16 ThetaComp7Max;
	u16 ThetaComp8Max;	
	s16 RealSpd;
	u16 ThetaComp;	
}THETA_COMP_PARA;

typedef enum{
	IPD_INIT = 0,
	IPD_HIGHREF = 1,
	IPD_LOWREF = 2,
	IPD_DATACHECK = 3,
	IPD_END = 4,
	IPD_FREE = 5,
	IPD_BOOTSTRAP_CAP_CHARGE = 6
}IPD_STATE;

typedef struct{
	unsigned char IPD_4Pulse_FLAG:1;
	unsigned char IPD_CHK_MECH:1;
	unsigned char IPD_MODE:1;
	unsigned char Reverse:5;
}IPD_FLAG_BIT;

typedef union
{
    IPD_FLAG_BIT bits;
    unsigned char all;
}IPD_FLAG;

typedef struct{
	unsigned char IPD_MAX_CHK_FLAG:1;
	unsigned char Reverse:7;
}IPD_FLAG_BIT2;

typedef union
{
    IPD_FLAG_BIT2 bits;
    unsigned char all;
}IPD_FLAG2;

typedef struct{
	s32 IPDidmaxvaluebuf[8];
	u16 IPDTheta;
	u16 IPDFinalTheta;
	s16 IPDIdref;
	s16 IPDIdcur;
	u16 IPDIdrefhigh_cnt;
	u16 IPDIdrefhigh_cnt_limit;
	u16 IPDtheta_change_cnt;
	u16 IPDtheta_change_cnt_limit;
	s16 IPDRealId;
	//s16 reverse1;
	u8 IPD_Time_CAP_Flag;
	u8 IPD_Time_Out_Flag;
	s16 reverse2;
	IPD_STATE ipd_state;
	u8 ipdphasenumber;
	u8 IPDid_buf_index;
	u8 IPDid_buf_index_temp;
	u8 IPDid_buf_index_temp2;
	IPD_FLAG ipdflag;
	IPD_FLAG2 ipdflag2;
	u16 Idget_start_point;
	u16 Idget_end_point;
	s16 reverse3;
	s32 idmaxvalue;
	s32 idmaxvalue2;
}IPD_PARA;

typedef struct
{
	unsigned char CurCtrl : 1;
	unsigned char SpdCtrl: 1;
	unsigned char SensorMode : 1;
	unsigned char MotorStart : 1;
	unsigned char ThetaComp : 1;
	unsigned char KSLFAdpt: 1;
	unsigned char IPD: 1;
	unsigned char Align: 1;	
} MOTOR_CTRL_FLAG_BIT;

typedef union
{
    MOTOR_CTRL_FLAG_BIT bits;
    unsigned char all;
}MOTOR_CTRL_FLAG;

typedef struct
{
	unsigned char FOCStart : 1;
	unsigned char ADC_EOC : 1;
	unsigned char DIR_CHG_FLAG: 1;
	unsigned char VOL_CTRL : 1;
	unsigned char Reverse: 4;	
} MOTOR_CTRL_FLAG2_BIT;

typedef union
{
    MOTOR_CTRL_FLAG2_BIT bits;
    unsigned char all;
}MOTOR_CTRL_FLAG2;

typedef struct
{
	unsigned char IPDMode_EN : 1;
	unsigned char IFMode_EN : 1;
	unsigned char Reverse: 6;	
} MOTOR_CTRL_FLAG3_BIT;

typedef union
{
    MOTOR_CTRL_FLAG3_BIT bits;
    unsigned char all;
}MOTOR_CTRL_FLAG3;

typedef struct
{
	unsigned char mbrake_flag: 1;	
	unsigned char Reverse: 7;
} SYS_CTRL_FLAG_BIT;

typedef union
{
    SYS_CTRL_FLAG_BIT bits;
    unsigned char all;
}SYS_CTRL_FLAG;

typedef enum{
	PhaseLack_Check_Delay = 0,
	PhaseLack_Check = 1,
	SLESSIdle = 2,
	SLESSInit = 3,
	BEMF_Brake = 6,
	StartupDelay = 7,
	IPD = 8,
	Alignment = 9,
	PWM_FREE = 10,
	CYCLE_BEMF_BRAKE_RELEASE = 11,
	//	
	UnderSpeedError = 30,
	OverSpeedError = 31,
	Brake_error = 32,
	PhaseLack_Check_error = 33,
	IFTestEND = 34,
	IPDTestEND = 35,
	//
	SpdDet = 60,
	ONFLY_SPD_CHK = 61,
	Active_Brake = 62,
	Startup = 63,
	Startup_Trans = 64,
	Connect = 65,
	FRONT_CLOSED_LOOP = 66,
	CLOSED_LOOP = 67,
	ADV_STARTUP = 68
}SENSORLESS_STATE;

typedef struct
{
	unsigned char UnderSpeedErrorFlag : 1;
	unsigned char HallCodeErrorFlag: 1;
	unsigned char BlockErrorFlag: 1;
	unsigned char OverVoltageErrorFlag: 1;
	unsigned char UnderVoltageErrorFlag: 1;
	unsigned char OverCurrentErrorFlag: 1;
	unsigned char LackPhaseErrorFlag: 1;
	unsigned char OverSpeedErrorFlag : 1;
}MOTOR_CTRL_ERROR_FLAG_BIT;

typedef union
{
	MOTOR_CTRL_ERROR_FLAG_BIT bits;
	unsigned char all;
}MOTOR_CTRL_ERROR_FLAG;

typedef struct
{
	unsigned char OverTempErrorFlag : 1;
	unsigned char BrakeErrorFlag : 1; 
	unsigned char Reverse : 6;
}MOTOR_CTRL_ERROR_FLAG2_BIT;

typedef union
{
	MOTOR_CTRL_ERROR_FLAG2_BIT bits;
	unsigned char all;
}MOTOR_CTRL_ERROR_FLAG2;

typedef struct
{
	unsigned char SpeedErrorEN : 1;
	unsigned char HallCodeErrorEN : 1;
	unsigned char BlockErrorEN: 1;
	unsigned char OverVoltageErrorEN : 1;
	unsigned char UnderVoltageErrorEN:1;
	unsigned char OverCurrentErrorEN:1;
	unsigned char LackPhaseErrorEN:1;
	unsigned char OverTempErrorEN: 1;	
}PROTECTION_FLAG_BIT;

typedef union
{
	PROTECTION_FLAG_BIT bits;
	unsigned char all;
}PROTECTION_FLAG;

typedef struct
{
	unsigned char ovp_mech : 1;
	unsigned char uvp_mech : 1;
	unsigned char otp_mech : 1;
	unsigned char blockrotor_mech : 1;
	unsigned char hallerr_mech : 1;
	unsigned char mCtlrfault_always_restart : 1;
	unsigned char spderr_mech :1;
	unsigned char Reverse : 1;
}PROTECTION_MECH_CTRL_BIT;

typedef union
{
	PROTECTION_MECH_CTRL_BIT bits;
	unsigned char all;
}PROTECTION_MECH_CTRL;

typedef enum{
	MCTRL_Idle = 0,
	MCTRL_Init = 1,
	MCTRL_CURCALIBRATION = 2,
	MCTRL_Run = 3,
	MCTRL_Fault = 4,
	MCTRL_Fault_Dealy = 5,
	MCTRL_Error = 6,
	MCTRL_Fault_Brake = 7,
	MCTRL_STOP_PROCESS = 8,
	MCTRL_STOP_BRAKE = 9
}MOTOR_CTRL_STATE;

typedef enum{
	PWM_FREE_NON = 0,
	PWM_FREE_STARTUP_DELAY = 1,
	PWM_FREE_BRAKE_ERR = 2,
	PWM_FREE_IDLE = 3,
	PWM_FREE_BEMF_BRAKE = 4
}PWM_FREE_STATE;

typedef enum
{
	PWM_CTRL_NON = 0,
	PWM_CTRL_FREE = 1,
	PWM_CTRL_RUN = 2,
	PWM_CTRL_IOFREE = 3,
	PWM_CTRL_IOBRAKE = 4,
	PWM_CTRL_FREE2 = 5
}PWM_CTRL_STATE;

typedef struct{
//Motor Control State
	MOTOR_CTRL_STATE mCtrlstate;
		
//Control Flag
	MOTOR_CTRL_FLAG mCtrlflag;
	
//Control Flag2
	MOTOR_CTRL_FLAG2 mCtrlflag2;	
	
//Error Flag
	MOTOR_CTRL_ERROR_FLAG mCtrl_Error_flag;
	
//Sensorless Contorl State
	SENSORLESS_STATE sless_state;
	
//Protection Function Enable
	PROTECTION_FLAG protflag;
	
//elec theta
	u16 Theta;
	u16 EstTheta;
	SINCOSCALC_PARA sincoscalc_para;
	
//Voltage Control
	s16 Vq_Ref;
	s16 Vd_Ref;
//Current Control
	s16 IQ_CMD;
	s16 Iq_Ref;
	s16 Id_Ref;
	s16 Iq_risingstep;
	s16 Iq_fallingstep;
	s16 Id_risingstep;
	s16 Id_fallingstep;
	
//Speed Control
	u16 current_control_tick_cnt;
	s16 Spd_CMD;
	s16 Spd_Ref;
	s16 Spd_Fbk;
	s16 Spd_risingstep;
	s16 Spd_fallingstep;
	
//Sensorless Control
	s16 SynSpd_H;
	s16 SynSpd_L;
	u16 Startup_Spd_level;
	s16 Motor_Brake_Spd;
	s16 Motor_Standstill_Bemf_Thr;
	u32 sless_cnt;
	u32 sless_cnt1;
	u32 StartupDelayCnt;
	u32 StartupDelayCntLimit;
	u32 IDQZERO_cnt;
	u32 sless_dirchg_mbrake_cnt;
	u32 startupspd_det_time;
	u32 high_spddet_cnt_limit;
	u32 low_spddet_cnt_limit;
	u32 IDQZERO_cnt_limit;
	u32 sless_dirchg_mbrake_cnt_limit;
	
//PMW Output
	u16 PWM_OUTA;
	u16 PWM_OUTB;
	u16 PWM_OUTC;
		
//Current Sample Offset Calibration
	s16 IABUF;
	s16 IBBUF;
	s16 Reverse1;
	s32 IACalBUF;
	s32 IBCalBUF;
	u8 ADCSampleCnt;
	
//Control Flag3
	MOTOR_CTRL_FLAG3 mCtrlflag3;
	
//I Align, V Align Selection
	u8 IALIGN_EN;
//I/F, V/F Selection
	u8 IF_EN;
	
	//u16 Reverse2;
	
//Theta Comp.
	THETA_COMP_PARA ThetaCompPara;
	s16 RealThetaComp;
	s16 ThetaCompStep;
		
//System Information
	s16 DC_Link_Voltage;
	s16 DC_Link_Current;
	s16 HeatsinkTemp;
	u8 mCtrl_fail_times_limit;
	u8 mCtrl_fail_times;

//IDC Calculation
	s16 IDC_Value;
	s16 IDC_FGAIN; 

//Block Rotor Portection(Hall Based)
	u32 BlockRotorCnt;
	u32 BlockRotorCntlimit;
	u32 restart_waiting_cnt;
	u32 restart_waiting_cnt_limit;
	u8 HallSectorTemp;

//Sensorless: Closed Loop
	s16 SLESS_Closedloop_InitCur;
	
//Sensorless Control - Over Speed 
	u16 OverSpeedLevel;
	u32 OverSpeedCnt;
	u32 OverSpeedCntlimit;
	
//DC bus ripple ellimination
	/*u16 Reverse3;
	s16 Reverse4;
	u16 Reverse5;
	u16 Reverse6;*/
	s32 vd_sum_base;
	s32 vq_sum_base;
	
	
//Initial Position Detection
	IPD_PARA IPDpara;
		
//Motor Control Error Flag2
	MOTOR_CTRL_ERROR_FLAG2 mCtrl_Error_flag2;
	
//Protection Mechanism Control
	PROTECTION_MECH_CTRL 	prot_mech_ctrl;

//DC bus ripple ellimination
	//u8 Reverse7;
	//u8 Reverse8;
	s16 VDC_Based;

//Sensorless Control
	//u8 Reverse9;
	u8 IF_Startup_Rate;
	u8 SVPWM_Mode_temp;
	s16 Last_SPDCMD;
	s16 Last_IQCMD;
	s16 Last_SPDFBK;
	u32 sless_mbrake_cnt;	
	u32 connect_lim_time;
	u32 front_clo_lim_time;
	u32 onfly_spd_det_time;
//Bemf-brake
	u32 bemf_brake_limited_time;
	s32 Reverse10;
	s32 Reverse11;
	s16 On_Fly_Startup_Max_Speed;
	//s16 Reverse12;
//Id error detection
	s16 Id_err_thr;
//Vd, Vq summary
	s32 vd_sum;
	s32 vq_sum;

//Active brake
	u8 Active_BRK_EN;
	u8 Reverse14;
	s16 active_brake_lowerlim_spd;
	u32 active_brake_spd_dettime;
	u32 active_brake_timeout;
	u16 actbrake_curloop_cnt;
	u16 actbrake_curloop_tick;
	s16 actbrake_cur_limit;
	s16 actbrake_cur_ramp;
	s16 actbrake_cur;
	
//SMO GSMOPOS adaptive flag
	u8 GSMOPOS_Adpt;

//System Control Flag
	SYS_CTRL_FLAG sysflag;
	
//Sensorless startup to connect
	u8 S2C_CHK_EN;
//Power limit
	u8 POW_CTRL_EN;
	s16 pow_lim_cur;
	s16 pow_lim_vol;
	s16 pow_lim_cur_step;
	s16 pow_lim_vol_fbk;
	s16 Reverse15;
	
//PhaseLack Check
	u32 PhaseLack_check_highpulse_cnt;
	u32 PhaseLack_check_lowpulse_cnt;
	u32 PhaseLack_check_OverCURlevel_cnt;
	s16 PhaseLack_check_CURlevel;
	s16 PhaseLack_check_CURCommand;
	
//ADC0 conversion result data buffer
	s16 ADC0_DR[8];
	s16 ADC0_HDR[4];
	
//Asymmetric PWM output data buffer
	u16 PWM_OUTAACR;
	u16 PWM_OUTACCR;
	u16 PWM_OUTBACR;
	u16 PWM_OUTBCCR;
	u16 PWM_OUTCACR;
	u16 PWM_OUTCCCR;

//SVPWM sector buffer
	u8 svsec[2];
	
//on fly speed check
	s16 on_fly_max_spd;
	
//Back-emf detection
	s16 Phase_A_vol;
	s16 Phase_B_vol;
	s16 Phase_C_vol;
	s16 Bemf_AB;
	s16 Bemf_BC;
	s16 Bemf_CA;
	CLARK_PARA bemf_clark;

//PWM control
	PWM_CTRL_STATE pwm_ctrl_state;
	PWM_FREE_STATE pwm_free_state;

//Speed Control
	u16 speed_control_tick;
	
//System control related
	u32 system_cnt;
}MCTRL_PARA;

//Dead-band compensation
typedef struct{
	SINCOSCALC_PARA dbc_sin_cos;
	s16 dbc_wma;
	u16 dbc_elec_theta;
	s16 dbc_ipark_cos;
	s16 dbc_ipark_sin;
	s16 dbc_id;
	s16 dbc_iq;
	s16 dbc_spdfbk;
	s16 dbc_id_filter;
	s16 dbc_iq_filter;
	s16 dbc_ialpha;
	s16 dbc_ibeta;
	s16 dbc_ia;
	s16 dbc_ib;
	s16 dbc_ic;
	u16 dbc_theta_tmp;
	s16 dbc_vd_comp;
	s16 dbc_vq_comp;
	s16 dbc_code;	
	s16 dbc_verr;
	s16 dbc_ref_low_spd;
	s16 dbc_ref_high_spd;
	s32 dbc_gain;
}DB_COMP_PARA;

typedef struct{
	s32 wr_lq_iq_g;
	s32 wr_ld_id_g;
	s32 wr_lamda_g;
	s32 wr_lq_iq;
	s32 wr_ld_id;
	s32 wr_lamda;
	s32 decp_wr;
	s32 decp_iq;
	s32 decp_id;
}DECP_PARA;

typedef struct{
	PID_PARA pid_para;
	s32 Vs_Ref;
	s32 Vs_Filter_Bandwidth;
	s32 Is_LIM;
	s32 Id_LIM;
	s32 Vs_Fdb;
	s32 Vs_Fdb_FOUT;
	s32 Id_ref;
	s32 Iq_ref;
}FIELD_WEAK_PARA;

typedef struct {
	s32 state_x1_old;
	s32 state_x2_old;
	s32 state_x1;
	s32 state_x2;
	s32 lamda_alpha;
	s32 lamda_beta;
	s32 gain_l_i;
	s32 gain_r_i_t;
	s32 gain_v_t;
	s32 lamda_q;
	s32 observer_gain;
	u16 EstTheta;
}NFO_PARA;

typedef union{
	MCTRL_PARA mCtrlp1;
	unsigned char DataMapArray[sizeof(MCTRL_PARA)];
}FOC_DATA_INDEX2;

typedef union{
	INVPARK_PARA invpark1;
	unsigned char DataMapArray[sizeof(INVPARK_PARA)];
}FOC_DATA_INDEX3;

typedef union{
	SVPWM_PARA svpwm1;
	unsigned char DataMapArray[sizeof(SVPWM_PARA)];
}FOC_DATA_INDEX4;

typedef union{
	PARK_PARA park1;
	unsigned char DataMapArray[sizeof(PARK_PARA)];
}FOC_DATA_INDEX5;

typedef union{
	CLARK_PARA clark1;
	unsigned char DataMapArray[sizeof(CLARK_PARA)];
}FOC_DATA_INDEX6;

typedef union{
	PID_PARA pidid1;
	unsigned char DataMapArray[sizeof(PID_PARA)];
}FOC_DATA_INDEX7;

typedef union{
	PID_PARA pidiq1;
	unsigned char DataMapArray[sizeof(PID_PARA)];
}FOC_DATA_INDEX8;

typedef union{
	PID_PARA pidhallspd1;
	unsigned char DataMapArray[sizeof(PID_PARA)];
}FOC_DATA_INDEX9;

typedef union{
	PID_PARA pidslessspd1;
	unsigned char DataMapArray[sizeof(PID_PARA)];
}FOC_DATA_INDEX10;

typedef union{
	IPARKLIMTI_PARA iparklimit1;
	unsigned char DataMapArray[sizeof(IPARKLIMTI_PARA)];
}FOC_DATA_INDEX11;

typedef union{
	POSEST_SMC_PARA posest_smc1;
	unsigned char DataMapArray[sizeof(POSEST_SMC_PARA)];
}FOC_DATA_INDEX12;

typedef union{
	IF_START_PARA IFstart1;
	unsigned char DataMapArray[sizeof(IF_START_PARA)];
}FOC_DATA_INDEX13;

typedef union{
	ALIGNMENT_PARA Align1;
	unsigned char DataMapArray[sizeof(ALIGNMENT_PARA)];
}FOC_DATA_INDEX14;

typedef union{
	CURSAMP_PARA cursamp1;
	unsigned char DataMapArray[sizeof(CURSAMP_PARA)];
}FOC_DATA_INDEX15;

typedef union{
	DB_COMP_PARA dbcomp_para;
	unsigned char DataMapArray[sizeof(DB_COMP_PARA)];
}FOC_DATA_INDEX18;

typedef union{
	DECP_PARA decp_para;
	unsigned char DataMapArray[sizeof(DECP_PARA)];
}FOC_DATA_INDEX19;

typedef union{
	RPO_PARA rpo_para;
	unsigned char DataMapArray[sizeof(RPO_PARA)];
}FOC_DATA_INDEX20;

typedef union{
	FIELD_WEAK_PARA fw_para;
	unsigned char DataMapArray[sizeof(FIELD_WEAK_PARA)];
}FOC_DATA_INDEX21;

typedef union{
	NFO_PARA nfo_para;
	unsigned char DataMapArray[sizeof(NFO_PARA)];
}FOC_DATA_INDEX22;

extern FOC_DATA_INDEX2 focdataindex2;
extern FOC_DATA_INDEX3 focdataindex3;
extern FOC_DATA_INDEX4 focdataindex4;
extern FOC_DATA_INDEX5 focdataindex5;
extern FOC_DATA_INDEX6 focdataindex6;
extern FOC_DATA_INDEX7 focdataindex7;
extern FOC_DATA_INDEX8 focdataindex8;
extern FOC_DATA_INDEX9 focdataindex9;
extern FOC_DATA_INDEX10 focdataindex10;
extern FOC_DATA_INDEX11 focdataindex11;
extern FOC_DATA_INDEX12 focdataindex12;
extern FOC_DATA_INDEX13 focdataindex13;
extern FOC_DATA_INDEX14 focdataindex14;
extern FOC_DATA_INDEX15 focdataindex15;
extern FOC_DATA_INDEX18 focdataindex18;
extern FOC_DATA_INDEX19 focdataindex19;
extern FOC_DATA_INDEX20 focdataindex20;
extern FOC_DATA_INDEX21 focdataindex21;
extern FOC_DATA_INDEX22 focdataindex22;

extern void InitFOCPARA(void);
extern void InitFOCLib(void);
extern void MotorCtrl(void);
extern void IniMCTRLSTATE(void);
extern void MotorControlStateMachine(void);
extern void SystemErrorDetection(void);

extern void SLESSInitFUNC(void);
extern void Startup_FUNC(void);
extern void Startup_Trans_SUB_FUNC(void);
extern void Startup_Trans_FUNC(void);
extern void InitSLESS_SPDPID(void);
extern void SLESS_ClosedLoop_InitCur(void);
extern void OPEN_LOOP_STARTUP_FUNC(IF_START_PARA *);
extern void ThetaCompFunc(THETA_COMP_PARA *);
extern void SpdDetFUNC(void);
extern void ONFLY_SPD_CHK_FUNC(void);

//Lib. Function
extern void IPark_Limitation(IPARKLIMTI_PARA *);
extern void SINCOSCalculator(SINCOSCALC_PARA *);
extern void SVPWM_GEN_2SHUNT(SVPWM_PARA *);
extern void SVPWM_GEN_1SHUNT(SVPWM_PARA *);
extern void SVPWM_VOL_2SHUNT(SVPWM_PARA *);
extern void cur_smp_1shunt(CURSAMP_PARA *,CLARK_PARA *);
extern void PID_FUNC1(PID_PARA *);
extern void SMCPOSEstimator(POSEST_SMC_PARA *);
extern void smc_time_measure_func(POSEST_SMC_PARA *);
extern void STARTUP_ALIGNMENT(ALIGNMENT_PARA *);
extern void IPD_FUNC(IPD_PARA *);
extern void DB_COMP_FUNC1(DB_COMP_PARA *);
extern void DB_COMP_FUNC2(DB_COMP_PARA *);
extern void DECP_FUNC(DECP_PARA *); 
extern void RPObserver(RPO_PARA *);
extern void S2C_Check(POSEST_SMC_PARA *);
extern void CON2CLO_FUNC(POSEST_SMC_PARA *);
extern void CON2CLO_RAMP_CALC(POSEST_SMC_PARA *);
extern void MotorCMDDIRDetection(void);
extern void SensorlessCtrlStateMachine(void);
extern void IQDControl(void);
extern void HALL_CLO_CONTROLLER(void);
extern void SLESS_CLO_CONTROLLER(void);
extern void CLO_UnderSPD_DET(void);
extern void CLO_OVERSPD_DET(void);
//extern void IF_START_FUNC_ADV(IF_START_PARA *);
extern void FLUX_WEAK_FUNC(FIELD_WEAK_PARA *);
extern void NFO(NFO_PARA *, POSEST_SMC_PARA *);
extern void NFO_SPD_CALC(NFO_PARA *, POSEST_SMC_PARA *);
extern void IF_ADV_START_FUNC(IF_START_PARA *Ifstart_para);

#endif
