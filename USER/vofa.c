#include "vofa.h"
#include <string.h>


// 发送单个浮点数
void VOFA_SendFloat(float data)
{
//    switch (current_protocol) {
//        case VOFA_PROTOCOL_RAW:
//            // 原始数据协议：直接发送4字节浮点数
//            USART_SendData_Direct(*((uint8_t*)&data + 0));
//            USART_SendData_Direct(*((uint8_t*)&data + 1));
//            USART_SendData_Direct(*((uint8_t*)&data + 2));
//            USART_SendData_Direct(*((uint8_t*)&data + 3));
//            break;
//            
//        case VOFA_PROTOCOL_FIREWATER:
//            // FireWater协议：数据+帧尾
//            USART_SendData_Direct(*((uint8_t*)&data + 0));
//            USART_SendData_Direct(*((uint8_t*)&data + 1));
//            USART_SendData_Direct(*((uint8_t*)&data + 2));
//            USART_SendData_Direct(*((uint8_t*)&data + 3));
//            USART_SendData_Direct(0x0D);  // CR
//            USART_SendData_Direct(0x0A);  // LF
//            break;
//            
//        case VOFA_PROTOCOL_JUSTFLOAT:
//            // JustFloat协议：直接发送4字节浮点数
//            USART_SendData_Direct(*((uint8_t*)&data + 0));
//            USART_SendData_Direct(*((uint8_t*)&data + 1));
//            USART_SendData_Direct(*((uint8_t*)&data + 2));
//            USART_SendData_Direct(*((uint8_t*)&data + 3));
//            break;
//    }

            USART_SendData_Direct(*((uint8_t*)&data + 0));
            USART_SendData_Direct(*((uint8_t*)&data + 1));
            USART_SendData_Direct(*((uint8_t*)&data + 2));
            USART_SendData_Direct(*((uint8_t*)&data + 3));
            USART_SendData_Direct(0x80);  // CR
            USART_SendData_Direct(0x7F);  // LF
}

// 发送浮点数数组
void VOFA_SendFloatArray(float *data, uint8_t count)
{
	uint8_t i;
	
    for (i = 0; i < count; i++) {
        VOFA_SendFloat(data[i]);
    }
}

// 发送Theta数据（推荐使用FireWater协议）
void VOFA_SendThetaData(float theta)
{
    // 使用FireWater协议发送Theta数据
    VOFA_SendFloat(theta);
}

// 发送完整的FOC数据（多通道）
void VOFA_SendFOCData(void)
{
    float data[6];  // 创建数据数组
    
    // 填充FOC数据
    data[0] = focdataindex2.mCtrlp1.Theta;      // 通道0：Theta
    data[1] = focdataindex2.mCtrlp1.IQ_CMD;     // 通道1：IQ命令
    data[2] = focdataindex2.mCtrlp1.Spd_CMD;    // 通道2：速度命令
//	  data[3] = focdataindex2.mCtrlp1.Id_CMD;     // 通道3：Id命令
    data[3] = 0.0f;     // 通道3：Id命令
    data[4] = 0.0f;                             // 通道4：预留
    data[5] = 0.0f;                             // 通道5：预留
    
    // 发送多通道数据
    VOFA_SendFloatArray(data, 6);
}