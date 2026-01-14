#ifndef _DEBUG_H_
#define _DEBUG_H_

#include "ht32f5xxxx_01.h"
#include "foc_lib.h"
#include "Hallbase.h"
#include "User.h"
#include "PDMA.h"
#include "USART.h"

#define TX_BUFFER_SIZE 14
#define RX_BUFFER_SIZE 10

//RF Control 
#define RFRECEIVE_TX_BUFFER_SIZE 1
#define RFRECEIVE_RX_BUFFER_SIZE 1

#define DATA_ACK_TIME_MSEC 8

typedef enum{
	REAL_SPD = 1,
	REAL_TORQUE = 2,
	DC_LINK_VOL = 3,
	DC_LINK_CUR = 4,
	HEATSINK_TEMP = 5,
	MOTORCTRL_ERR_STATUS = 6
}DATA_SELEC;

typedef struct{
	u8 Debug_BUF[TX_BUFFER_SIZE];
	u8 RX_DEBUG_BUF[RX_BUFFER_SIZE];
	u32 DebugChecksum;
	//Data Receive Related
	u8 DR_DataIndex;
	u16 DR_DataAddress;
	u8 DR_DataByteNumber;
	u32 DR_Data;
	u32 DR_Checksum;
	u8 *data1addr;
	u8 *data2addr;
	u8 *data3addr;
	u8 *data4addr;
	u8 *data5addr;
	u8 *data6addr;
	u8 *data7addr;
	u8 *data8addr;
	u8 *data9addr;
	u8 *data10addr;
	DATA_SELEC DataSelection;
	DATA_SELEC DataSelectionBuf;
	u8 DataChgFlag;
	u8 usart_data_receive_delay_flag;
	u16 usart_data_receive_delay_cnt;
	u8 data_write_success_flag;
	u8 data_ack_cnt;
#ifdef EVB_65240
#if (CFAN_EVB_65240 ==1)
	//RF Control
	u8 RFRECEIVE_TX_BUFFER[RFRECEIVE_TX_BUFFER_SIZE];
	u8 RFRECEIVE_RX_BUFFER[RFRECEIVE_RX_BUFFER_SIZE];
#endif
#endif
}DEBUG_PARA;

typedef struct{
	u8 FOCDataReadFlag;
	u8 index1;
	u8 index2;
	u8 index3;
	u8 index4;
	u16 address1;
	u16 address2;
	u16 address3;
	u16 address4;
	u8 bytenumber1;
	u8 bytenumber2;
	u8 bytenumber3;
	u8 bytenumber4;
	u8 ZeroValue;
}FOCDATAREAD_PARA;

typedef union{
	FOCDATAREAD_PARA focdataredpara;
	unsigned char DataMapArray[sizeof(FOCDATAREAD_PARA)];
}FOC_DATA_INDEX17;

typedef struct{
	FOC_DATA_INDEX17 *indexreverse0;
	FOC_DATA_INDEX17	*indexreverse1;
	FOC_DATA_INDEX2 *index2addr;
	FOC_DATA_INDEX3 *index3addr;
	FOC_DATA_INDEX4 *index4addr;
	FOC_DATA_INDEX5 *index5addr;
	FOC_DATA_INDEX6 *index6addr;
	FOC_DATA_INDEX7 *index7addr;
	FOC_DATA_INDEX8 *index8addr;
	FOC_DATA_INDEX9 *index9addr;
	FOC_DATA_INDEX10 *index10addr;
	FOC_DATA_INDEX11 *index11addr;
	FOC_DATA_INDEX12 *index12addr;
	FOC_DATA_INDEX13 *index13addr;
	FOC_DATA_INDEX14 *index14addr;
	FOC_DATA_INDEX15 *index15addr;
	FOC_DATA_INDEX16 *index16addr;
	FOC_DATA_INDEX17 *index17addr;
	FOC_DATA_INDEX18 *index18addr;
	FOC_DATA_INDEX19 *index19addr;
	FOC_DATA_INDEX20 *index20addr;
	FOC_DATA_INDEX21 *index21addr;
	FOC_DATA_INDEX22 *index22addr;
}FOCDATAINDEX_MUX;

typedef union{
	FOCDATAINDEX_MUX focindex_mux ;
	u8 *indexaddr[23];
}FOCDATAINDEX_MUX_ARRAY;

extern DEBUG_PARA debugp1;
extern FOC_DATA_INDEX17 focdataindex17;
extern void Init_DebugPARA(void);
extern void FOCDataWriteFUNC(void);
extern void FOCDataReadFUNC(void);
extern void FOCDataMonitor(void);
extern void RFCMDWriteFUNC(unsigned char);
extern unsigned char RFDataReadFUNC(void);
#endif
