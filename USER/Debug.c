#include "Debug.h"

DEBUG_PARA debugp1;
FOC_DATA_INDEX17 focdataindex17;
FOCDATAINDEX_MUX_ARRAY findex_array;


void Init_FOCDATAREAD_PARA(void)
{
	focdataindex17.focdataredpara.FOCDataReadFlag = 0;
	focdataindex17.focdataredpara.index1 = 2;
	focdataindex17.focdataredpara.index2 = 2;
	focdataindex17.focdataredpara.index3 = 4;
	focdataindex17.focdataredpara.index4 = 6;
	focdataindex17.focdataredpara.address1 = 40;
	focdataindex17.focdataredpara.address2 = 6;
	focdataindex17.focdataredpara.address3 = 4;
	focdataindex17.focdataredpara.address4 = 0;
	focdataindex17.focdataredpara.bytenumber1 = 2;
	focdataindex17.focdataredpara.bytenumber2 = 2;
	focdataindex17.focdataredpara.bytenumber3 = 2;
	focdataindex17.focdataredpara.bytenumber4 = 2;
	focdataindex17.focdataredpara.ZeroValue = 0;
}

void Init_FINDEX_ARRAY(void)
{
	findex_array.focindex_mux.indexreverse0 = &focdataindex17;
	findex_array.focindex_mux.indexreverse1 = &focdataindex17;
	findex_array.focindex_mux.index2addr = &focdataindex2;
	findex_array.focindex_mux.index3addr = &focdataindex3;
	findex_array.focindex_mux.index4addr = &focdataindex4;
	findex_array.focindex_mux.index5addr = &focdataindex5;
	findex_array.focindex_mux.index6addr = &focdataindex6;
	findex_array.focindex_mux.index7addr = &focdataindex7;
	findex_array.focindex_mux.index8addr = &focdataindex8;
	findex_array.focindex_mux.index9addr = &focdataindex9;
	findex_array.focindex_mux.index10addr = &focdataindex10;
	findex_array.focindex_mux.index11addr = &focdataindex11;
	findex_array.focindex_mux.index12addr = &focdataindex12;
	findex_array.focindex_mux.index13addr = &focdataindex13;
	findex_array.focindex_mux.index14addr = &focdataindex14;
	findex_array.focindex_mux.index15addr = &focdataindex15;
	findex_array.focindex_mux.index16addr = &focdataindex16;
	findex_array.focindex_mux.index17addr = &focdataindex17;
	findex_array.focindex_mux.index18addr = &focdataindex18;
	findex_array.focindex_mux.index19addr = &focdataindex19;
	findex_array.focindex_mux.index20addr = &focdataindex20;
	findex_array.focindex_mux.index21addr = &focdataindex21;
	findex_array.focindex_mux.index22addr = &focdataindex22;
}

void Init_DebugPARA(void)
{
	debugp1.Debug_BUF[0] = 0x00;
	debugp1.Debug_BUF[1] = 0x00;
	debugp1.Debug_BUF[2] = 0x00;
	debugp1.Debug_BUF[3] = 0x00;
	debugp1.Debug_BUF[4] = 0x00;
	debugp1.Debug_BUF[5] = 0x00;
	debugp1.Debug_BUF[6] = 0x00;
	debugp1.Debug_BUF[7] = 0x00;
	debugp1.Debug_BUF[8] = 0x00;
	debugp1.Debug_BUF[9] = 0x00;
	debugp1.Debug_BUF[10] = 0x00;
	debugp1.Debug_BUF[11] = 0x00;
	debugp1.Debug_BUF[12] = 0x00;
	debugp1.Debug_BUF[13] = 0x00;
	debugp1.RX_DEBUG_BUF[0] = 0x00;
	debugp1.RX_DEBUG_BUF[1] = 0x00;
	debugp1.RX_DEBUG_BUF[2] = 0x00;
	debugp1.RX_DEBUG_BUF[3] = 0x00;
	debugp1.RX_DEBUG_BUF[4] = 0x00;
	debugp1.RX_DEBUG_BUF[5] = 0x00;
	debugp1.RX_DEBUG_BUF[6] = 0x00;
	debugp1.RX_DEBUG_BUF[7] = 0x00;
	debugp1.RX_DEBUG_BUF[8] = 0x00;
	debugp1.DebugChecksum = 0;
	debugp1.DR_DataAddress = 0;
	debugp1.DR_DataByteNumber = 0;
	debugp1.data1addr = 0;
	debugp1.data2addr = 0;
	debugp1.data3addr = 0;
	debugp1.data4addr = 0;
	debugp1.data5addr = 0;
	debugp1.data6addr = 0;
	debugp1.data7addr = 0;
	debugp1.data8addr = 0;
	debugp1.data9addr = 0;
	debugp1.data10addr = 0;
	debugp1.DataSelection = REAL_SPD;
	debugp1.DataSelectionBuf = REAL_SPD;
	debugp1.DataChgFlag = 0;
	debugp1.usart_data_receive_delay_flag = 0;
	debugp1.usart_data_receive_delay_cnt = 0;
	debugp1.data_write_success_flag = 0;
	debugp1.data_ack_cnt = 0;
#ifdef EVB_65240
#if (CFAN_EVB_65240 ==1)	
	debugp1.RFRECEIVE_TX_BUFFER[0] = 0;
	debugp1.RFRECEIVE_RX_BUFFER[0] = 0;
#endif
#endif
	Init_FINDEX_ARRAY();
	Init_FOCDATAREAD_PARA();
}

void FOCDataWrite(u8 DataIndex,u16 DataAddress,u32 Data,u8 ByteNumber){
	if(ByteNumber == 1){
		*(findex_array.indexaddr[DataIndex]+DataAddress) = Data;
	}
	else if(ByteNumber == 2){
		*(findex_array.indexaddr[DataIndex]+DataAddress) = Data;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 1) = Data>>8;
	}
	else if(ByteNumber == 3){
		*(findex_array.indexaddr[DataIndex]+DataAddress) = Data;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 1) = Data>>8;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 2) = Data>>16;
	}
	else if(ByteNumber == 4){
		*(findex_array.indexaddr[DataIndex]+DataAddress) = Data;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 1) = Data>>8;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 2) = Data>>16;
		*(findex_array.indexaddr[DataIndex]+DataAddress + 3) = Data>>24;
	}
}

/**********************************************
* Function Name :	FOCDataWriteFUNC
* Description :		FOC data input to ht32 foc solution   
*
**********************************************/
void FOCDataWriteFUNC(void)
{
#if (USART_DATA_BRIDGE == 1)
	if (PDMA_GetFlagStatus(PDMA_CH0, PDMA_FLAG_TC))
	{
			PDMA_ClearFlag(PDMA_CH0, PDMA_FLAG_TC);
			debugp1.DR_Checksum = (debugp1.RX_DEBUG_BUF[0] + debugp1.RX_DEBUG_BUF[1] + debugp1.RX_DEBUG_BUF[2] + debugp1.RX_DEBUG_BUF[3] + debugp1.RX_DEBUG_BUF[4] + debugp1.RX_DEBUG_BUF[5] + debugp1.RX_DEBUG_BUF[6] + debugp1.RX_DEBUG_BUF[7] + debugp1.RX_DEBUG_BUF[8]) & 0x000000FF;
			if((debugp1.RX_DEBUG_BUF[0] == 0xAA)&&(debugp1.DR_Checksum == debugp1.RX_DEBUG_BUF[9]))
			{
				debugp1.DR_DataIndex = debugp1.RX_DEBUG_BUF[1];
				debugp1.DR_DataAddress = debugp1.RX_DEBUG_BUF[2] + (debugp1.RX_DEBUG_BUF[3]<<8); 
				debugp1.DR_DataByteNumber = debugp1.RX_DEBUG_BUF[4];
				debugp1.DR_Data = debugp1.RX_DEBUG_BUF[5] + (debugp1.RX_DEBUG_BUF[6]<<8) + (debugp1.RX_DEBUG_BUF[7]<<16) + (debugp1.RX_DEBUG_BUF[8]<<24);
				FOCDataWrite(debugp1.DR_DataIndex,debugp1.DR_DataAddress ,debugp1.DR_Data,debugp1.DR_DataByteNumber);
				debugp1.data_write_success_flag = 1;
			}
			debugp1.usart_data_receive_delay_flag = 1;
			USART_RxCmd(HT_USART0, DISABLE);
			USART_PDMACmd(HT_USART0, USART_PDMAREQ_RX, DISABLE);
	}
	if(debugp1.usart_data_receive_delay_flag == 1){
		if(++debugp1.usart_data_receive_delay_cnt>1){
			debugp1.usart_data_receive_delay_cnt = 0;
			debugp1.usart_data_receive_delay_flag= 0;
			USART_FIFOReset(HT_USART0,USART_FIFO_RX);
			USART_RxCmd(HT_USART0, ENABLE);
			USART_PDMACmd(HT_USART0, USART_PDMAREQ_RX, ENABLE);
			PDMA_USART_RX_RESET();
		} 
	}
#endif

#if	(UART_DATA_BRIDGE == 1)
	if (PDMA_GetFlagStatus(PDMA_CH2, PDMA_FLAG_TC))
	{
			PDMA_ClearFlag(PDMA_CH2, PDMA_FLAG_TC);
			debugp1.DR_Checksum = (debugp1.RX_DEBUG_BUF[0] + debugp1.RX_DEBUG_BUF[1] + debugp1.RX_DEBUG_BUF[2] + debugp1.RX_DEBUG_BUF[3] + debugp1.RX_DEBUG_BUF[4] + debugp1.RX_DEBUG_BUF[5] + debugp1.RX_DEBUG_BUF[6] + debugp1.RX_DEBUG_BUF[7] + debugp1.RX_DEBUG_BUF[8]) & 0x000000FF;
			if((debugp1.RX_DEBUG_BUF[0] == 0xAA)&&(debugp1.DR_Checksum == debugp1.RX_DEBUG_BUF[9]))
			{
				debugp1.DR_DataIndex = debugp1.RX_DEBUG_BUF[1];
				debugp1.DR_DataAddress = debugp1.RX_DEBUG_BUF[2] + (debugp1.RX_DEBUG_BUF[3]<<8); 
				debugp1.DR_DataByteNumber = debugp1.RX_DEBUG_BUF[4];
				debugp1.DR_Data = debugp1.RX_DEBUG_BUF[5] + (debugp1.RX_DEBUG_BUF[6]<<8) + (debugp1.RX_DEBUG_BUF[7]<<16) + (debugp1.RX_DEBUG_BUF[8]<<24);
				FOCDataWrite(debugp1.DR_DataIndex,debugp1.DR_DataAddress ,debugp1.DR_Data,debugp1.DR_DataByteNumber);
				debugp1.data_write_success_flag = 1;
			}
			PDMA_UART_RX_RESET();
	}
#endif
}

u8 * FOCDataRead(u8 DataIndex,u16 DataAddress)
{
	u8 *DataReadAddrTemp = 0;
	
	DataReadAddrTemp = findex_array.indexaddr[DataIndex]+DataAddress;
	
	return DataReadAddrTemp;
}

/**********************************************
* Function Name :	FOCDataMonitor
* Description :		FOC data output to workshop monitor   
*
**********************************************/
void FOCDataMonitor(void)
{
	//Data1
	if(focdataindex17.focdataredpara.bytenumber1 == 1){
		debugp1.data1addr = FOCDataRead(focdataindex17.focdataredpara.index1,focdataindex17.focdataredpara.address1);
		debugp1.data2addr = FOCDataRead(17,18);
	}
	else if(focdataindex17.focdataredpara.bytenumber1 == 2){
		debugp1.data1addr = FOCDataRead(focdataindex17.focdataredpara.index1,focdataindex17.focdataredpara.address1);
		debugp1.data2addr = FOCDataRead(focdataindex17.focdataredpara.index1,focdataindex17.focdataredpara.address1 + 1);
	}
	else{
		debugp1.data1addr = FOCDataRead(focdataindex17.focdataredpara.index1,focdataindex17.focdataredpara.address1);
		debugp1.data2addr = FOCDataRead(focdataindex17.focdataredpara.index1,focdataindex17.focdataredpara.address1 + 1);
	}

	//Data2
	if(focdataindex17.focdataredpara.bytenumber2 == 1){
		debugp1.data3addr = FOCDataRead(focdataindex17.focdataredpara.index2,focdataindex17.focdataredpara.address2);
		debugp1.data4addr = FOCDataRead(17,18);
	}
	else if(focdataindex17.focdataredpara.bytenumber2 == 2){
		debugp1.data3addr = FOCDataRead(focdataindex17.focdataredpara.index2,focdataindex17.focdataredpara.address2);
		debugp1.data4addr = FOCDataRead(focdataindex17.focdataredpara.index2,focdataindex17.focdataredpara.address2 + 1);
	}
	else{
		debugp1.data3addr = FOCDataRead(focdataindex17.focdataredpara.index2,focdataindex17.focdataredpara.address2);
		debugp1.data4addr = FOCDataRead(focdataindex17.focdataredpara.index2,focdataindex17.focdataredpara.address2 + 1);
	}
	
	//Data3
	if(focdataindex17.focdataredpara.bytenumber3 == 1){
		debugp1.data5addr = FOCDataRead(focdataindex17.focdataredpara.index3,focdataindex17.focdataredpara.address3);
		debugp1.data6addr = FOCDataRead(17,18);
	}
	else if(focdataindex17.focdataredpara.bytenumber3 == 2){
		debugp1.data5addr = FOCDataRead(focdataindex17.focdataredpara.index3,focdataindex17.focdataredpara.address3);
		debugp1.data6addr = FOCDataRead(focdataindex17.focdataredpara.index3,focdataindex17.focdataredpara.address3 + 1);
	}
	else{
		debugp1.data5addr = FOCDataRead(focdataindex17.focdataredpara.index3,focdataindex17.focdataredpara.address3);
		debugp1.data6addr = FOCDataRead(focdataindex17.focdataredpara.index3,focdataindex17.focdataredpara.address3 + 1);
	}
	
	//Data4
	if(focdataindex17.focdataredpara.bytenumber4 == 1){
		debugp1.data7addr = FOCDataRead(focdataindex17.focdataredpara.index4,focdataindex17.focdataredpara.address4);
		debugp1.data8addr = FOCDataRead(17,18);
	}
	else if(focdataindex17.focdataredpara.bytenumber4 == 2){
		debugp1.data7addr = FOCDataRead(focdataindex17.focdataredpara.index4,focdataindex17.focdataredpara.address4);
		debugp1.data8addr = FOCDataRead(focdataindex17.focdataredpara.index4,focdataindex17.focdataredpara.address4 + 1);
	}
	else{
		debugp1.data7addr = FOCDataRead(focdataindex17.focdataredpara.index4,focdataindex17.focdataredpara.address4);
		debugp1.data8addr = FOCDataRead(focdataindex17.focdataredpara.index4,focdataindex17.focdataredpara.address4 + 1);
	}
	
	//Data5
	if(debugp1.DataChgFlag == 0)
	{
		switch(debugp1.DataSelection){
			case REAL_SPD:
				debugp1.data9addr = &focdataindex2.DataMapArray[40];
				debugp1.data10addr = &focdataindex2.DataMapArray[41];
				debugp1.DataSelectionBuf = REAL_SPD;
				debugp1.DataSelection = REAL_TORQUE;
				debugp1.DataChgFlag  = 1;
				break;
			case REAL_TORQUE:
				debugp1.data9addr = &focdataindex5.DataMapArray[2];
				debugp1.data10addr = &focdataindex5.DataMapArray[3];
				debugp1.DataSelectionBuf = REAL_TORQUE;
				debugp1.DataSelection = DC_LINK_VOL;
				debugp1.DataChgFlag  = 1;
				break;
			case DC_LINK_VOL:
				debugp1.data9addr = &focdataindex2.DataMapArray[196];
				debugp1.data10addr = &focdataindex2.DataMapArray[197];
				debugp1.DataSelectionBuf = DC_LINK_VOL;
				debugp1.DataSelection = DC_LINK_CUR;
				debugp1.DataChgFlag  = 1;
				break;
			case DC_LINK_CUR:
				debugp1.data9addr = &focdataindex2.DataMapArray[198];
				debugp1.data10addr = &focdataindex2.DataMapArray[199];
				debugp1.DataSelectionBuf = DC_LINK_CUR;
				debugp1.DataSelection = HEATSINK_TEMP;
				debugp1.DataChgFlag  = 1;
				break;
			case HEATSINK_TEMP:
				debugp1.data9addr = &focdataindex2.DataMapArray[200];
				debugp1.data10addr = &focdataindex2.DataMapArray[201];
				debugp1.DataSelectionBuf = HEATSINK_TEMP;
				debugp1.DataSelection = MOTORCTRL_ERR_STATUS;		
				debugp1.DataChgFlag  = 1;
				break;
			case MOTORCTRL_ERR_STATUS:
				debugp1.data9addr = &focdataindex2.DataMapArray[3];
				debugp1.data10addr = &focdataindex2.DataMapArray[324];
				debugp1.DataSelectionBuf = MOTORCTRL_ERR_STATUS;
				debugp1.DataSelection = REAL_SPD;
				debugp1.DataChgFlag  = 1;
				break;
		}
		//Data ack info.
		if(debugp1.data_write_success_flag == 1){
			debugp1.DataSelectionBuf |= 0x80;
			if(++debugp1.data_ack_cnt>=DATA_ACK_TIME_MSEC){
				debugp1.data_ack_cnt = 0;
				debugp1.data_write_success_flag = 0;
				debugp1.DataSelectionBuf &= (~(0x80));
			}
		}
	}
}


void FOCDataReadFUNC(void)
{
#if (USART_DATA_BRIDGE == 1)
	//PDMA USART Tx	
	if(HT_PDMA->ISR & (0x00000100))//PDMA_GetFlagStatus(PDMA_CH1, PDMA_FLAG_TC)
	{
		//PDMA_ClearFlag(PDMA_CH1, PDMA_FLAG_TC);
		HT_PDMA->ISCR |= 0x00000100;
		debugp1.Debug_BUF[0] = 0xAA;
		debugp1.Debug_BUF[1] = ((*debugp1.data2addr)) & 0xFF;
		debugp1.Debug_BUF[2] = ((*debugp1.data1addr)) & 0xFF;
		debugp1.Debug_BUF[3] = ((*debugp1.data4addr)) & 0xFF;
		debugp1.Debug_BUF[4] = ((*debugp1.data3addr)) & 0xFF;
		debugp1.Debug_BUF[5] = ((*debugp1.data6addr)) & 0xFF;
		debugp1.Debug_BUF[6] = ((*debugp1.data5addr)) & 0xFF;
		debugp1.Debug_BUF[7] = ((*debugp1.data8addr)) & 0xFF;
		debugp1.Debug_BUF[8] = ((*debugp1.data7addr)) & 0xFF;
		if(debugp1.DataChgFlag){
			debugp1.DataChgFlag = 0;
			debugp1.Debug_BUF[9] = ((*debugp1.data10addr)) & 0xFF;
			debugp1.Debug_BUF[10] = ((*debugp1.data9addr)) & 0xFF;
			debugp1.Debug_BUF[11] = debugp1.DataSelectionBuf;
		}		
		debugp1.DebugChecksum  = (debugp1.Debug_BUF[0] + debugp1.Debug_BUF[1] + debugp1.Debug_BUF[2] + debugp1.Debug_BUF[3] + debugp1.Debug_BUF[4] + debugp1.Debug_BUF[5] + \
		debugp1.Debug_BUF[6] + debugp1.Debug_BUF[7] + debugp1.Debug_BUF[8] + debugp1.Debug_BUF[9] + debugp1.Debug_BUF[10] + debugp1.Debug_BUF[11]);
		debugp1.Debug_BUF[12] = (debugp1.DebugChecksum) & 0xFF;
		debugp1.DebugChecksum  = (debugp1.Debug_BUF[0] ^ debugp1.Debug_BUF[1] ^ debugp1.Debug_BUF[2] ^ debugp1.Debug_BUF[3] ^ debugp1.Debug_BUF[4] ^ debugp1.Debug_BUF[5] ^ \
		debugp1.Debug_BUF[6] ^ debugp1.Debug_BUF[7] ^ debugp1.Debug_BUF[8] ^ debugp1.Debug_BUF[9] ^ debugp1.Debug_BUF[10] ^ debugp1.Debug_BUF[11]);
		debugp1.Debug_BUF[13] = (debugp1.DebugChecksum) & 0xFF;
		//PDMA_USART_TX_RESET();
		HT_PDMA->PDMACH1.CR = WIDTH_8BIT | H_PRIO | SRC_ADR_LIN_INC | DST_ADR_FIX;
		
		HT_PDMA->PDMACH1.SADR = (u32)debugp1.Debug_BUF;
		
		HT_PDMA->PDMACH1.DADR = (u32)&HT_USART0->DR;
		
		HT_PDMA->PDMACH1.TSR = (TX_BUFFER_SIZE<<16) | (1);
		
		HT_PDMA->PDMACH1.CR |= (1UL);
	}			
#endif
	
#if	(UART_DATA_BRIDGE == 1)
	//PDMA UART Tx		
	if (PDMA_GetFlagStatus(PDMA_CH3, PDMA_FLAG_TC))
	{
		PDMA_ClearFlag(PDMA_CH3, PDMA_FLAG_TC);
		debugp1.Debug_BUF[0] = 0xAA;
		debugp1.Debug_BUF[1] = ((*debugp1.data2addr)) & 0xFF;
		debugp1.Debug_BUF[2] = ((*debugp1.data1addr)) & 0xFF;
		debugp1.Debug_BUF[3] = ((*debugp1.data4addr)) & 0xFF;
		debugp1.Debug_BUF[4] = ((*debugp1.data3addr)) & 0xFF;
		debugp1.Debug_BUF[5] = ((*debugp1.data6addr)) & 0xFF;
		debugp1.Debug_BUF[6] = ((*debugp1.data5addr)) & 0xFF;
		debugp1.Debug_BUF[7] = ((*debugp1.data8addr)) & 0xFF;
		debugp1.Debug_BUF[8] = ((*debugp1.data7addr)) & 0xFF;
		if(debugp1.DataChgFlag){
			debugp1.DataChgFlag = 0;
			debugp1.Debug_BUF[9] = ((*debugp1.data10addr)) & 0xFF;
			debugp1.Debug_BUF[10] = ((*debugp1.data9addr)) & 0xFF;
			debugp1.Debug_BUF[11] = debugp1.DataSelectionBuf;
		}		
		debugp1.DebugChecksum  = (debugp1.Debug_BUF[0] + debugp1.Debug_BUF[1] + debugp1.Debug_BUF[2] + debugp1.Debug_BUF[3] + debugp1.Debug_BUF[4] + debugp1.Debug_BUF[5] + \
		debugp1.Debug_BUF[6] + debugp1.Debug_BUF[7] + debugp1.Debug_BUF[8] + debugp1.Debug_BUF[9] + debugp1.Debug_BUF[10] + debugp1.Debug_BUF[11]);
		debugp1.Debug_BUF[12] = (debugp1.DebugChecksum) & 0xFF;
		debugp1.DebugChecksum  = (debugp1.Debug_BUF[0] ^ debugp1.Debug_BUF[1] ^ debugp1.Debug_BUF[2] ^ debugp1.Debug_BUF[3] ^ debugp1.Debug_BUF[4] ^ debugp1.Debug_BUF[5] ^ \
		debugp1.Debug_BUF[6] ^ debugp1.Debug_BUF[7] ^ debugp1.Debug_BUF[8] ^ debugp1.Debug_BUF[9] ^ debugp1.Debug_BUF[10] ^ debugp1.Debug_BUF[11]);
		debugp1.Debug_BUF[13] = (debugp1.DebugChecksum) & 0xFF;
		PDMA_UART_TX_RESET();	
	}				
#endif
}

#ifdef EVB_65240
#if (CFAN_EVB_65240 ==1)
//Transmit value to RF receiver
void RFCMDWriteFUNC(unsigned char cmd_value)
{
		//PDMA UART Tx		
		if (PDMA_GetFlagStatus(PDMA_CH3, PDMA_FLAG_TC))
		{
			PDMA_ClearFlag(PDMA_CH3, PDMA_FLAG_TC);
			debugp1.RFRECEIVE_TX_BUFFER[0] = cmd_value & 0xFF;
			PDMA_UART_TX_RESET();	
		}				
}
//Receive value from RF receiver
unsigned char RFDataReadFUNC(void)
{
	unsigned char rfdata;
		//PDMA UART Rx
		if (PDMA_GetFlagStatus(PDMA_CH2, PDMA_FLAG_TC)){
				PDMA_ClearFlag(PDMA_CH2, PDMA_FLAG_TC);
				PDMA_UART_RX_RESET();
				rfdata = debugp1.RFRECEIVE_RX_BUFFER[0];
		}
		else{
			rfdata = 0;
		}
		return rfdata;
}
#endif
#endif
