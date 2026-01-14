#ifndef _USER_PARA_H_
#define _USER_PARA_H_

//Created by: BLDC Motor Workshop, Version 1.1.0

#define VERSION_ID 0203

#define ENABLE_FUNCTION 1
#define DISABLE_FUNCTION 0 

//Evaluation Board Setting
#define HT32F65232_EVB  0
#define HT32F65240_EVB  1
#define HT32F65532G_EVB  0
#define HT32F65540G_EVB  0

//Power Board Setting
#define MOTOR_HVPB  1
#define MOTOR_MVPB  0
#define MOTOR_LVPB  0

//Specific Application
#define CFAN_EVB_65240  0

//HT32F65xxx Setting
#define MCU_VOL  3.3

//Monitor Communication
#if (CFAN_EVB_65240 == 1)
#define UART_BAUDRATE 19200
#else
#define UART_BAUDRATE  2000000
#endif

#define USART_BAUDRATE  2000000

#define USART_DATA_BRIDGE  1
#define UART_DATA_BRIDGE  0
#define MONITOR_EN ENABLE_FUNCTION
#define FOCISR_MONITOR_EN  ENABLE_FUNCTION


//Motor Parameters
#define Motor_Rated_Speed  55000.0
#define Pole_Pairs 1
#define DC_Voltage_Rated  310.0
#define RS_OHM  5.1
#define Lq_mH  12.5
#define Ld_mH  9.4
#define Lamda  0.01469 //Unit: V/(rad/sec)

//Hall Sensor Parameters
#define Hall_Phase_Lead_Angle  0.0

#define Hall0_Sector_Number  0
#define Hall1_Sector_Number  2
#define Hall2_Sector_Number  4
#define Hall3_Sector_Number  3
#define Hall4_Sector_Number  6
#define Hall5_Sector_Number  1
#define Hall6_Sector_Number  5
#define Hall7_Sector_Number  0

#define Hall_Sector1_Degree  270.0
#define Hall_Sector2_Degree  330.0
#define Hall_Sector3_Degree  30.0
#define Hall_Sector4_Degree  90.0
#define Hall_Sector5_Degree  150.0
#define Hall_Sector6_Degree  210.0

//DC Power Board Hardware setting
#define VDCBus_Max  367.640
#define VDCBus_Min  127.260
#define VDC_R1_KOHM  1200.0
#define VDC_R2_KOHM  10.0
#define R_Shunt  0.04
#define ACTIVE_HIGH 0 
#define ACTIVE_LOW 1
#define Inverter_HighSide_Active  ACTIVE_HIGH
#define Inverter_LowSide_Active  ACTIVE_HIGH

//PWM
#define PWM_CLK  20000
#define PWM_DEADTIME  1.7
#define PWM_OUT_LIMIT_PCT  87
//(PWM_DEADTIME_Mode == 1) : Dead-Time Range 0 ~ 2.11 usec
//(PWM_DEADTIME_Mode == 2) : Dead-Time Range 2.13 ~ 4.23 usec
//(PWM_DEADTIME_Mode == 3) : Dead-Time Range 4.26 ~ 8.40 usec
//(PWM_DEADTIME_Mode == 4) : Dead-Time Range 8.53 ~ 16.8 usec
#define PWM_DEADTIME_Mode  1
#define FOC_PWMCYCLE  1
	
//Current Sensing Method
#define SINGLE_SHUNT 0
#define TWO_SHUNT 1
#define CURSAMP_SHUNT_MODE  TWO_SHUNT

//1-Shunt Current Sensing Delay Time
#define POWER_SWITCH_TURN_ON_TIME_USEC  0.1
#define OPA_RISING_TIME_USEC   0.9
#define OPA_SETTLING_TIME_USEC  0.4

//OPA Gain Calculator
#define OP_R1_OHM  15000
#define OP_R2_OHM  15000
#define OP_R3_OHM  7500.0
#define OP_R4_OHM  820.0
#define OP_R5_OHM  180.0
#define OP_R6_OHM  820.0
#define OP_R7_OHM  180.0
#define DAC_Level  7 //HT32F65240:Range:0-63,HT32F65232:0-255
#define INT_DAC 0
#define EXT_CMPXN 1
#define CMP_INPUT_SEL  INT_DAC
#define EXT_R1  48000
#define EXT_R2  2000

//Protection
//OCP
#define OCP_SW  ENABLE_FUNCTION
#define DISABLEPWM 0
#define TURNONLOWSIDESWITCH 1
#define OCP_PrtMech  DISABLEPWM
//OVP & UVP
#define VDC_OVP_SW  ENABLE_FUNCTION
#define VDC_OVP_PrtMech  DISABLEPWM
#define VDC_UVP_SW  ENABLE_FUNCTION
#define VDC_UVP_PrtMech  DISABLEPWM
//Lock Rotor with Hall Sensor
#define BRP_SW  ENABLE_FUNCTION
#define BRP_Time_MSEC  1000
#define BRP_PrtMech  DISABLEPWM
//Hall Code Error
#define HALLERROR_PRT  ENABLE_FUNCTION
#define HALLERROR_PrtMech  DISABLEPWM
//Over Temperature Protection
#define OTP_SW  DISABLE_FUNCTION
#define OTP_PrtMech  DISABLEPWM
#define OTP_DIGITAL_Max 2048
//Sensorless Over Speed & Under Speed
#define SPDERR_PROT_EN  ENABLE_FUNCTION
#define OVER_SPD_LEVEL_RPM  54000
#define SENSORLESS_OVERSPD_CNT_MSEC  200
#define SENSORLESS_SYNSPD_L_PCT  0.05
#define SENSORLESS_LOWSPDDET_CNT_MSEC  200
#define SPDERR_PrtMech  DISABLEPWM
#define IDERR_THR_A  2.000
//Motor Control Fault 
#define MCTRL_FAULT_RESTART_TIMES  3
#define MCTRL_FAULT_WAITTING_MSEC  1000
#define MCTRL_FAULT_ALWAYS_RESTART  DISABLE_FUNCTION

//Hall Sensors
#define COMMUTAION_COMPENSATION_WEIGHT  10.0
#define HALL_AVGSPD_FILTER_WEIGHT  100.0
#define MODE_CAP180 	1 
#define MODE_CAP360 	2
#define TIMER_CAP_MODE  MODE_CAP180
#define HALL_DIRCHG_THETA_OFFSET_DEGREE  0.0
#define HALL_STARTUP_LEAD_THETA_DEGREE  0.0

//Control Method setting
//Control Mode Selection
#define HALL_SENSOR 0
#define SENSORLESS 1
#define SENSORMODE  SENSORLESS

//Control Method
#define SPD_CONTROL_EN  1
#define CUR_CONTROL_EN  0
//Anti Regeneration Power
#define ANTI_RGP_EN  ENABLE_FUNCTION
//SVPWM Method
#define SVPWM5 0
#define SVPWM7 1
#define SVPWM_MODE  SVPWM7

//Speed Control
#define SPD_CTRL_SYN_FOC  ENABLE_FUNCTION
#define SPDCMD_RISINGSTEP_RPM  6.0
#define SPDCMD_FALLINGSTEP_RPM  4.0
//Torque Control Setting
#define IQ_RISINGSTEP_A  0.005
#define IQ_FALLINGSTEP_A  0.005

//PID
#define PID_REZ_Q15 0
#define PID_REZ_Q13 1
#define PID_REZ  PID_REZ_Q13
#define CURCTRL_TICKS_PER_SPDCTRL  10
//Hall Speed Regulator
#define HALLSPD_PID_KP_PCT  100.0
#define HALLSPD_PID_KI_PCT  0.8
#define HALLSPD_PID_KD_PCT  0.0
#define HALLSPD_PID_INTEGRAL_OUTMAX_PCT  99.0
#define HALLSPD_PID_OUTMAX_PCT  99.0
//Sensorless Speed Control
#define SLESSSPD_PID_KP_PCT  300.0
#define SLESSSPD_PID_KI_PCT  1.0
#define SLESSSPD_PID_KD_PCT  0.0
#define SLESSSPD_PID_INTEGRAL_OUTMAX_PCT  99.0
#define SLESSSPD_PID_OUTMAX_PCT  99.0
//Flux(Id) Regulator
#define ID_PID_KP_PCT  400.0
#define ID_PID_KI_PCT  20.0
#define ID_PID_KD_PCT  0.00
#define ID_PID_INTEGRAL_OUTMAX_PCT  99.0
#define ID_PID_OUTMAX_PCT  99.0
//Torque(Iq) Regulator
#define IQ_PID_KP_PCT  400.0
#define IQ_PID_KI_PCT  20.0
#define IQ_PID_KD_PCT  0.00
#define IQ_PID_OUTMAX_PCT  99.0
#define IQ_PID_INTEGRAL_OUTMAX_PCT  99.0


//FOC Sensorless
//Sliding Mode Observer + CORDIC
#define SLESS_AVGSPD_FILTER_WEIGHT  2.5
#define Speed_Execution_Rate  1
#define KSLF_ADAPTIVE_EN  ENABLE_FUNCTION
#define KSLF_OFFSET_PCT  1.2
#define F_G_AUTO_CALC  1
#define FSMOPOS  763
#define GSMOPOS  4869
//Adaptively adjust GSMOPOS
#define GSMOPOS_ADAPTIVE_FALG DISABLE_FUNCTION
#define FG_RIGHT_SHITFT_VAL  0

//Phase Angle Compensation
#define THETA_COMP_EN  ENABLE_FUNCTION
#define THETA_COMP_STEP_ANGLE  0.01
#define THETA_COMP_SPD1_RPM  5000.0
#define THETA_COMP_SPD2_RPM  10001.0
#define THETA_COMP_SPD3_RPM  20001.0
#define THETA_COMP_SPD4_RPM  25001.0
#define THETA_COMP_SPD5_RPM  30001.0
#define THETA_COMP_SPD6_RPM  33001.0
#define THETA_COMP_SPD7_RPM  35001.0
#define THETA_COMP_SPD8_RPM  42000.0
#define THETA_COMP1_MAX_DEGREE  10.0
#define THETA_COMP2_MAX_DEGREE  20.0
#define THETA_COMP3_MAX_DEGREE  30.0
#define THETA_COMP4_MAX_DEGREE  40.0
#define THETA_COMP5_MAX_DEGREE  45.0
#define THETA_COMP6_MAX_DEGREE  45.0
#define THETA_COMP7_MAX_DEGREE  45.0
#define THETA_COMP8_MAX_DEGREE  50.0

//Sensorless: Start up
//On Fly Condition
#define ONFLY_CTLR_EN  DISABLE_FUNCTION
#define ONFLY_SPD_THR_RPM  4000.00
#define ON_FLY_STARTUP_MAX_SPEED_RPM  5000.00
#define OVER_ONFLY_SPD_THR_TIME_MSEC  200
#define ONFLY_SPD_DET_TIME_MSEC 1000
//Motor Speed Detection before Open Loop Start-up
#define STARTUPSPD_DET_TIME_MSEC   500
#define MOTOR_STAND_STILL_BEMF_THR  100
#define SENSORLESS_STARTUP_DELAY_CNT_MSEC  0
//Change Motor Rotation Direction
#define MBRAKE_SPD_LEVEL_RPM 4000
/*Motor Position Observer by BEMF*/
#define BEMF_FILTER_WEIGHT_PCT  2.00
#define RPO_AVGSPD_FILTER_WEIGHT  20.00
/*Bemf brake*/
#define BEMF_BRAKE_TIME_OUT_MSEC  20000
/*Active brake*/
#define ACTIVE_BRAKE_EN DISABLE_FUNCTION
#define ACTIVE_BRAKE_LOWER_SPD_RPM  60.00
#define ACTIVE_BRAKE_SPD_DET_TIME_MSEC 50
#define ACTIVE_BRAKE_TIME_OUT_MSEC  10000
#define ACTIVE_BRAKE_CURLOOP_TICK  80
#define ACTIVE_BRAKE_CUR_LIM_A  0.2
#define ACTIVE_BRAKE_CUR_RAMP_A  0.001
//Sensorless: Initial position detection(IPD)
#define IPD_EN  DISABLE_FUNCTION
#define IPD_TIME_BASE  0
#define IPD_CUR_EN  1
#define FOC_TICKS_PER_IPDHIGHREF  6
#define FOC_TICKS_PER_IPDLOWREF  8
#define IPD_CUR_A  0.52
#define IPD_4PULSE_EN  DISABLE_FUNCTION
#define IPD_ID_CHK_FLAG  DISABLE_FUNCTION
#define IPD_CUR_GET_START_POINT  1
#define IPD_CUR_GET_END_POINT  5
#define IPD_MODE_EN DISABLE_FUNCTION
//Sensorless: Alignment
#define SLESS_IALIGN  ENABLE_FUNCTION
#define SLESS_ALIGN_CUR_A  0.2
#define SLESS_ALIGN_DUTY_CYCLE_PCT  5.0
#define SLESS_ALIGN_TIME_MSEC  0
#define SLESS_ALIGN2_CUR_A  0.5
#define SLESS_ALIGN2_DUTY_CYCLE_PCT  5.0
#define SLESS_ALIGN2_TIME_MSEC  100


//Sensorless: I/F Ramp, V/F Ramp
#define IF_STARTUP_EN  ENABLE_FUNCTION
//Duty Cycle Setting Range: 0.000 ~ 1.000(0.0% ~ 100%) 
#define INIT_VF_DUTY_CYCLE  0
#define VF_DUTY_CYCLE1  10.0
#define VF_DUTY_CYCLE2  0
#define VF_DUTY_CYCLE3  0
#define VF_DUTY_CYCLE4  0
#define VF_DUTY_CYCLE5  0
#define VF_BASE_FACTOR (((float)(OP_R3_OHM))/((float)(OP_R6_OHM)+(float)(OP_R7_OHM)))
#define VF_BASE	((MCU_VOL)/(2.0* R_Shunt * VF_BASE_FACTOR))
//Init. Step
#define IF_INITSPD_RPM  0
#define IF_SYN_DELAY_TIME_MSEC  20000
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_INIT_CUR_A  0.4
#else
#define IF_INIT_CUR_A (INIT_VF_DUTY_CYCLE * VF_BASE)/(100.0)
#endif
//Step1
#define IF_STARTUP_DURATION1_TIME_MSEC  600
#define IF_SYNSPD_RPM1  1000.0
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_STARTUP_CUR1_A  0.5
#else
#define IF_STARTUP_CUR1_A (VF_DUTY_CYCLE1 * VF_BASE)/(100.0)
#endif
//Step2
#define IF_STARTUP_DURATION2_TIME_MSEC  500
#define IF_SYNSPD_RPM2  2000.0
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_STARTUP_CUR2_A  0.5
#else
#define IF_STARTUP_CUR2_A (VF_DUTY_CYCLE2 * VF_BASE)/(100.0)
#endif
//Step3
#define IF_STARTUP_DURATION3_TIME_MSEC  0
#define IF_SYNSPD_RPM3  0.0
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_STARTUP_CUR3_A  0.0002
#else
#define IF_STARTUP_CUR3_A (VF_DUTY_CYCLE3 * VF_BASE)/(100.0)
#endif
//Step4
#define IF_STARTUP_DURATION4_TIME_MSEC  0
#define IF_SYNSPD_RPM4  0.0
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_STARTUP_CUR4_A  0.0001
#else
#define IF_STARTUP_CUR4_A (VF_DUTY_CYCLE4 * VF_BASE)/(100.0)
#endif
//Step5
#define IF_STARTUP_DURATION5_TIME_MSEC  0
#define IF_SYNSPD_RPM5   0.0
#if (IF_STARTUP_EN  == ENABLE_FUNCTION)
#define IF_STARTUP_CUR5_A  0.0001
#else
#define IF_STARTUP_CUR5_A (VF_DUTY_CYCLE5 * VF_BASE)/(100.0)
#endif
//I/F Ramp Test Mode Enable
#define IF_MODE_EN DISABLE_FUNCTION
//I/F Advance
#define ADV_STARTUP_MODE_EN  ENABLE_FUNCTION
#define ADV_STARTUP_RATE  10
#define ADV_STARTUP_NORMAL_TIME_MSEC  700
#define ADV_STARTUP_DETECT_TIME_MSEC  3
#define ADV_STARTUP_DELTA_THETA_THR_DEGREE  100.0
#define ADV_STARTUP_DELTA_THETA_ACC_THR_DEGREE  150.0
#define ADV_STARTUP_DET_DELTA_THETA_THR_DEGREE  3

//Deadband Compensation
#define VOL_DBC DISABLE_FUNCTION
#define DBC_GAIN_PCT  11.0
#define DBC_CUR_WMA_PCT  10.0
#define DBC_LSPD_LEVEL_PCT  15.0
#define DBC_HSPD_LEVEL_PCT  16.0

//Current loop decouple
#define CUR_DCP  0


//Power limit
#define POW_CTRL_ENABLE  DISABLE_FUNCTION
#define DC_CUR_FILTER_WEIGHT_PCT  20.0
#define POW_LIM_CUR_A  0.2
#define POW_LIM_CUR_STEP_A  0.01

//Connection from I/F Ramp to Close Loop
#define CON2CLO_LINEAR_CONN_EN  DISABLE_FUNCTION
#define CON2CLO_THETA_ERROR_DEGREE  5.0
#define CON2CLO_DTHETA_WMA_PCT  1.0
#define CON2CLO_PERIOD_MSEC  10.00
#define CON2CLO_LIM_TIME_MSEC  2000
#define NONLINEAR_CONN_THETA_ERROR_GAIN_PCT  5.0
#define NONLINEAR_CONN_DELTA_THETA_GAIN_PCT  5.0
#define FRONT_CLO_LIM_TIME_MSEC  50

//PhaseLack Check
#define PHASELACK_CHECK_SW  DISABLE_FUNCTION
#define FOC_TICKS_PER_PHASELACK_CHECK_HIGHPULSE  10
#define FOC_TICKS_PER_PHASELACK_CHECK_OVERCUR  5
#define PHASELACK_CHECK_CUR_A  0.5
#define PHASELACK_CHECK_LEVEL_A  0.1

//Flux Weakeing
#define FW_EN  ENABLE_FUNCTION
#define FW_PI_KP_PCT  2.5
#define FW_PI_KI_PCT  0.3
#define FW_PI_OUTMAX_PCT 30.0
#define FW_PI_INTEGRAL_OUTMAX_PCT  30.0
#define FW_PI_VSREF_PCT  98.0
#define FW_VS_FILTER_PCT  10.0
#define FW_IS_LIM_A  1.000
#define FW_ID_LIM_A  0.40

//DC Bus ripple supression
#define DC_RIPPLE_SUPRESS_EN  DISABLE_FUNCTION

//SVPWM
#define OVER_MODULATION_EN  DISABLE_FUNCTION

//Nonlinear Flux Observer
#define NFO_LAMDA_BASE  0.1
#define NFO_GAIN  9000

//Sensorless Estimator Type
#define EST_SMO 0
#define EST_NFO 1
#define SLESS_EST_TYPE  EST_SMO

#endif
