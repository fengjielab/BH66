//====================================================================//

//************************************//
//通讯部分代码需要重新编写//
//***********************************//
#include "typedef.h"
#include "bsp_misc.h"


#include "communicate.h"
#include "BH66F2650.h"
#include "cmdmsg.h"

#include "bodyfat_r.h"
#include "uart.h"
//#include "bsp_task.h"
#include "..\BH66F26x0_BodyFat_SDK\SDK_Interface.h"


volatile u8 g_CommCallBackEnable;
COMM_BUF_T CommBufCb;

volatile u8 adc_uponce;
volatile u8 weight_uponce;
volatile u8 impedance_uponce;

volatile u8 get_version;

volatile u8 heart_trace;

volatile u8 adc_trace;
volatile u8 weight_trace;
//u8 IsRsep;
volatile u16 RespTimerCnt;
volatile u16 TimeOnTrace;

volatile  u8 EventResp;

volatile u8 GetRespWt;
volatile u8 GetRespBia;
volatile u8 GetRespWake;
volatile u8 GetRespSleep;


VERSION Vertab;
COM_DATA_T ComData;


u8 BufWakeStore[2];
u8 BufDownStore[2];
u8 BufImpStore[10];
u8 BufWtStore[4];
u8 BufAdcStore[6];
u8 BufVerStore[5];
u8 BufRespStore[2];




void InitCommBuf(PCOMM_BUF_T pCommBuf, u8* rx_buf, u8*tx_buf)
{
	pCommBuf->rx_buf = rx_buf;
	pCommBuf->tx_buf = tx_buf;
	
}

void UploadHeart()
{

}
void UploadStart()
{
	BufDownStore[0] = DISINTERACTIVE_MODE;
	BufDownStore[1] = EVENT_START_BH66;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufDownStore, 2);
}


void UploadWake()
{
	BufWakeStore[0] = INTERACTIVE_MODE;
	BufWakeStore[1] = EVENT_WAKEUP_WT;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufWakeStore, 2);
}

void UploadSleep()
{
	BufDownStore[0] = INTERACTIVE_MODE;
	BufDownStore[1] = EVENT_SLEEP_WT;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufDownStore, 2);
}



void UploadWhight()
{
	//u8 buf[4];
	u16 PresentWt;
	PresentWt = SDKWeight.DataCurrent;
	BufWtStore[0] = DISINTERACTIVE_MODE;
	BufWtStore[1] = EVENT_SEND_WEIGHT;
	BufWtStore[2] = (u8)PresentWt;
	BufWtStore[3] = (u8)(PresentWt >> 8);
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData,(u8*)BufWtStore, 4);
}

void UploadAdc()
{
	//u8 i;
	//u8 buf[6];
	u32 PresentAdc;
	PresentAdc = SDKADCFilterData.Current;
	BufAdcStore[0] = DISINTERACTIVE_MODE;
	BufAdcStore[1] = EVENT_SEND_WTADC;
	BufAdcStore[2] = (u8)PresentAdc;
	BufAdcStore[3] = (u8)(PresentAdc >> 8);
	BufAdcStore[4] = (u8)(PresentAdc >> 16);
	BufAdcStore[5] = (u8)(PresentAdc >> 24);
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufAdcStore, 6);
}


//阻抗发送接口待考量
void UploadImpedance()
{
	//u8 buf[6];
	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
	FUN_GETBODYRX(PresentAdc);	
	//测量完成输出阻抗数据
	impedance_uponce = 1;
	BHSDKState = ENTER_WEIGHT_NORMAL;	
	BufImpStore[0] = INTERACTIVE_MODE;
	BufImpStore[1] = EVENT_SEND_BFP;
	BufImpStore[2] = HT_ENCRY_BH66;
	BufImpStore[3] = HT_TOW_ARMS;
	BufImpStore[4] = (u8)PresentAdc;
	BufImpStore[5] = (u8)(PresentAdc >> 8);;
	BufImpStore[6] = (u8)Body_Rx;
	BufImpStore[7] = (u8)(Body_Rx >> 8);
	BufImpStore[8] = (u8)(Body_Rx >> 16);
	BufImpStore[9] = (u8)(Body_Rx >> 24);
	//CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufImpStore, 10);
}

void UploadVersion()
{
	//u8 buf[5];	
	BufVerStore[0] = DISINTERACTIVE_MODE;
	BufVerStore[1] = EVENT_SEND_VERSION;
	BufVerStore[2] = Vertab.Major_Version_Number;
	BufVerStore[3] = Vertab.Minor_Version_Number;
	BufVerStore[4] = Vertab.Build_Number;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufVerStore, 5);
}

void UploadResp()
{
	//u8 buf[2];
	BufRespStore[0] = DISINTERACTIVE_MODE;
	BufRespStore[1] = EventResp;  //发送具体响应事件
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufRespStore, 2);
}



void AndroidWake_Proc()
{	
	if (wakeup_android)
	{
		if(SDKWeight.DataCurrent > WakeWeight)	
		{
			wakedown_android = 1;
			wakeup_android = 0;
			ComData.wake_resp_cnt = 0;
			GetRespWake = 0;
			RespTimerCnt = 0;
			UploadWake();
		}
	}
}

//在唤醒后执行下称
void AndroidDown_Proc()
{
	if(wakedown_android == 1)
	{
		if(SDKWeight.DataCurrent < WakeWeight)	
		{
			wakedown_android = 0;
			ComData.sleep_resp_cnt = 0;
			GetRespSleep = 0;
			RespTimerCnt = 0;
			UploadSleep();
		}
	}
}


void Trace_Heart_Toggle()
{
	if(heart_trace)
	{
		heart_trace = 0;
	}
	else
	{
		heart_trace = 1;
	}

}


void Trace_Wt_Toggle()
{
	if(weight_trace)
	{
		weight_trace = 0;
	}
	else
	{
		weight_trace = 1;
	}

}

void Trace_Adc_Toggle()
{
	if(adc_trace)
	{
		adc_trace = 0;
	}
	else
	{
		adc_trace = 1;
	}

}

void print_cali (u8 state, u8 time)
{
	u8 buf[2];
	if(Delay_8ms_flag >= time)
	{
		Delay_8ms_flag = 0;
		switch(state)
		{
			case Cali_CAL0:
				buf[0] = 0x00;
				buf[1] = 0x00;
				break;
			case Cali_CAL1:
				buf[0] = 0x11;
				buf[1] = 0x11;
				break;		
			case Cali_CAL2:
				buf[0] = 0x22;
				buf[1] = 0x22;
				break;
			case Cali_CAL3:
				buf[0] = 0x33;
				buf[1] = 0x33;
				break;
			default:
				buf[0] = 0x44;
				buf[1] = 0x44;
				break;
			}
			//buf[0] = 0xF0;
			//buf[1] = 0x70;
			//gv8u_ext_uart_txdata[2] = state;
			//gv8u_ext_uart_txdata[3] = state;
			//buf[4] = 0xF1;
			Urat_Tx_Buf(buf, 2);    
	}
	
}

//测试用
void PowerOnUartTx(PCOM_DATA_T pmsg)
{
	 
	//u8 i =0;
	u8 buf[5];
	buf[0] = 0xaa;
	buf[1] = ComData.d_port;
 	buf[2] = ComData.s_port;
	buf[3] = pmsg->d_port;
	buf[4] = pmsg->s_port;
	Urat_Tx_Buf(buf, 5);

}

void ComDataCopy(PCOM_DATA_T  pcom, PCOM_DATA_T pmsg)
{
	pcom->len = pmsg->len;
	pcom->d_port = pmsg->d_port;
	pcom->s_port = pmsg->s_port;
	pcom->resp = pmsg->resp;
	pcom->event = pmsg->event;

}



void UnpackRxData(PCOM_DATA_T pmsg)
{
	//u8 cnt;
	//u8 *data;
	//PCOM_DATA_T  pmsg; 
	//pmsg = (PCOM_DATA_T)&(pCommBuf->rx_buf[1]);
	//MemCpyU8((u8*)&ComData, pmsg, sizeof(COM_DATA_T));
	//180705测试内存复制出错，有地方更改comdata?
	//180706MemCpyU8函数使用出错，原因待查找。
	//MemCpyU8((u8*)&ComData, (u8*)&pmsg, 5);
	ComDataCopy((PCOM_DATA_T)&ComData, pmsg);
	//data = pmsg->data; //接收安卓版数据一般为空
	//只处理称重板和阻抗板数据
	//优先发送响应，发送任务有超时等待模式，200ms,发送5次。都没有回应则认为发送失败
	//相应模式的通讯失败，则通知主控板进行IP检查，目前没写180707
	if(pmsg->d_port == DEVICE_HT_WEIGHT || DEVICE_HT_BODY_FAT|| DEVICE_ALL)
	{
		//相应接口与COMDATA 中
		//if(pmsg->resp == INTERACTIVE_MODE)
		//{
			//pCommBuf->rx_resp = 1;
		//}
		switch(pmsg->event)
			{
				case EVENT_GET_VERSION:
					 get_version = 1;
					 break;
				case EVENT_GET_WEIGHT:
					// PowerOnUartTx( pmsg);
					 EventResp = EVENT_RESPONSE_GETWT;
					 weight_uponce = 1;
					 break;
				case EVENT_GET_BFP:
					 BHSDKState = ENTER_IMPEDANCE;	
					 EventResp = EVENT_RESPONSE_GETBIA;
					 break;
			 	case EVENT_BEATHEART:
					 EventResp = EVENT_RESPONSE_HEART;
					 break;					 
			    case EVENT_RST_BH66: //复位命令
					 _rstc = 0xff;
				     break;
			    case EVENT_CALIBRAT_WEIGHT:
					 BHSDKState = ENTER_WEIGHT_CAL;
					 SDKWeight.flag.b.IsNeedTare = 1;	
					 break;
				case EVENT_SET_ZERO:
					 BHSDKState = ENTER_WEIGHT_NORMAL;	
					 SDKWeight.flag.b.IsNeedTare = 1;			
					 break;
			    case EVENT_TRACE_WEIGHT:
					 Trace_Wt_Toggle();
				     break;
				 case EVENT_TRACE_WTADC:
				 	 Trace_Adc_Toggle();
				     break;
				 case EVENT_GET_WTADC:
				 	 adc_uponce = 1;
				     break;
				//收到这些事件才会进行重发置零
				 case EVENT_RESPONSE_WAKE:
					 GetRespWake = TRUE;
					 break;	
				 case EVENT_RESPONSE_SLEEP:
					 GetRespSleep = TRUE;
					 break;	
				 case EVENT_RESPONSE_UPWT:
					 GetRespWt = TRUE;
					 break;	
				 case EVENT_RESPONSE_UPBIA:
					 GetRespBia = TRUE;
					 break;						 

				default:
					 break;	
				}
	}
		
}

void PrintRx()
{
	
	Urat_Tx_Buf(CommBufCb.rx_buf, UartRxNum);
}

void PrintCRC(u16 crc, u16 crcc)
{
	u8 buf[4];
	buf[0] = (u8)crc;
	buf[1] = (u8)(crc >> 8);
	buf[2] = (u8)crcc;
	buf[3] = (u8)(crcc >> 8);	
	Urat_Tx_Buf(buf, 4);
}

void PrintRxBuf()
{
	
}

//此处需要增加unpack_databuf。暂存查找的头部与尾部数据180707；
u8 CommGetFrame(PCOMM_BUF_T pCommBuf)
{
	u16	crc;
	//FifoLen = UART_RXLEN_MAX;
	//Tail = FRAMETAIL;	
	//PrintRx();
	//不进行查找尾部，用LEN直接判断TAIL
	//if(StrFind((u8*)&Tail, pCommBuf->rx_buf, FifoLen) == pCommBuf->rx_len)
	pCommBuf->rx_len = pCommBuf->rx_buf[1];
	if(pCommBuf->rx_len > RX_BUF_SIZE )
	{
		return 0;
	}
	if(pCommBuf->rx_buf[0] == FRAMEHEAD && pCommBuf->rx_buf[pCommBuf->rx_len -1] == FRAMETAIL)
	{		
		pCommBuf->rx_crc = (((u16)(pCommBuf->rx_buf[pCommBuf->rx_len -2]))<<8) + pCommBuf->rx_buf[pCommBuf->rx_len -3];
		crc = Cal_CrcHL((u8*)&(pCommBuf->rx_buf[0]), (pCommBuf->rx_len)- 3);
		if(pCommBuf->rx_crc == crc)
		{
			UnpackRxData((PCOM_DATA_T)&(pCommBuf->rx_buf[1]));
			//UnpackRxData((u8*)&(pCommBuf->rx_buf[2]));
			//PrintCRC(pCommBuf->rx_crc, crc);
			//PowerOnUartTx();
			return 1;
		}
		else
		{
			PrintCRC(pCommBuf->rx_crc, crc);
			return 2;
		}		
	}
	PrintRx();
	//PrintRxBuf();
	return 0;
}

//data 从resp开始
void CommSendFrame(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8* data, u8 len)
{
	u8 i;
	u16 crc;
	i = 0;

	pCommBuf->tx_len = len + 7;
	pCommBuf->tx_buf[i++] = FRAMEHEAD;
	pCommBuf->tx_buf[i++] = pCommBuf->tx_len;	
	pCommBuf->tx_buf[i++] = pComData->d_port;
	pCommBuf->tx_buf[i++] = pComData->s_port;
	while(len--)
	{	
		pCommBuf->tx_buf[i++] = *data++;
	}
	crc = Cal_CrcHL((u8*)&(pCommBuf->tx_buf[0]), (pCommBuf->tx_len)- 3);
	pCommBuf->tx_buf[i++] = (u8)crc;
	pCommBuf->tx_buf[i++] = (u8)(crc >> 8);
	pCommBuf->tx_buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(pCommBuf->tx_buf, pCommBuf->tx_len);
}

//测试无法初始化指针赋值？
//data 为字节长度到校验字节之间的数据
#if 0
void CommSendFrame(PCOMM_BUF_T pCommBuf, u8*data, u8 len)
{
	u8 i;
	i = 0;


	pCommBuf->tx_len = len + 2;

	
	//pCommBuf->tx_buf[i++] = FrameHead;
	pCommBuf->tx_buf[i++] = pCommBuf->tx_len;
	//CommBuf->tx_buf[i++] = WtDevice;
	while(len--)
	{	
		pCommBuf->tx_buf[i++] = *data++;
	}
	pCommBuf->tx_buf[i++] = BCC_Check((u8*)&(pCommBuf->tx_buf[0]), pCommBuf->tx_len - 1);
	pCommBuf->tx_buf[i++] = FrameTail;

	//if(gbv_UartTxBusy == 0)
	//{
	//	ClearFifo(pCommBuf->tx_buf, UART_TXLEN_MAX);
	//}
	/*

		PCOMM_BUF_T pCommBuf;
		pCommBuf = (PCOMM_BUF_T)&CommBufCb; 
		pCommBuf->tx_buf[0] = 0x11;
		pCommBuf->tx_buf[1] = 0x22;
		pCommBuf->tx_buf[2] = 0x33;
		pCommBuf->tx_buf[3] = 0x44;
	*/

	
	gbv_UartTxBusy = 1;
	lu8v_ProtocolTxBufoffset = 0;
	if(_tidle == 1) 
	{	
		GCC_NOP();
		if(_txif == 1)
		{
			//在中断回调中完成剩余数据发送
			UartTxLen = pCommBuf->tx_len + 1;
			_txr_rxr = FrameHead;	
			
		}
	}

}
#endif

void CalibrationSuccess()
{
	u8 buf[5];
	if (CalibrationFlag)
	{
		CalibrationFlag = 0;
		buf[0] = 0xF0;
		buf[1] = 0x70;
		buf[2] = 0x88;
		buf[3] = 0x88;
		buf[4] = 0xF1;
		Urat_Tx_Buf(buf, 5);		
	}

	
}
void CalibrationFail()
{
	u8 buf[5];
	if (CalibrationFlag)
	{
		CalibrationFlag = 0;
		buf[0] = 0xF0;
		buf[1] = 0x70;
		buf[2] = 0xff;
		buf[3] = 0xff;
		buf[4] = 0xF1;
		Urat_Tx_Buf(buf, 5);		
	}
}



extern u8 testcolur;
void Trace_Proc()
{
	
	if (TimeOnTrace> TraceTime)
	{

		TimeOnTrace = 0;
		if(weight_trace)
		{
			UploadWhight();			
		}
		if(adc_trace)
		{
			UploadAdc();		
		}
		if(heart_trace)
		{
			UploadHeart();		
		}
	}

}

void Terminal_Proc()
{
	u8 rxcnt; 
	rxcnt = lu8v_ProtocolRxBufoffset;
	if(rxcnt)
	{
		MemCpyU8((u8*)tx_buffer, (u8*)rx_buffer,rxcnt);
		gbv_UartTxBusy = 1;
		if(_tidle == 1) 
		{	
			GCC_NOP();
			if(_txif == 1)
			{
				//在中断回调中完成剩余数据发送
				UartTxLen = rxcnt;
				_txr_rxr = tx_buffer[0];					
			}
		}
	}

}




void Resp_TX_Proc(PSTR_DATA_T pbuf, u8 len, u8 *respcnt, u8*RespTrue)
{
	//PSTR_DATA_T pbuf;
	//pbuf = (PSTR_DATA_T)buf;
	if(pbuf->resp == INTERACTIVE_MODE)
	{	
		if(*RespTrue == 0 &&  *respcnt < 4)
		{
			*respcnt +=  1 ;	
			//Urat_Tx_Buf(respcnt, 1);
			CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)pbuf, len);	
		}
	}	
}
//在第一次发送中通讯中做重发清零

void CommDTX_Proc()
{
	if(RespTimerCnt > 250 )
	{
	
		RespTimerCnt = 0;
		Resp_TX_Proc((PSTR_DATA_T)BufWakeStore, 2, (u8*)&ComData.wake_resp_cnt, (u8*)&GetRespWake);
		Resp_TX_Proc((PSTR_DATA_T)BufDownStore, 2, (u8*)&ComData.sleep_resp_cnt, (u8*)&GetRespSleep);
		Resp_TX_Proc((PSTR_DATA_T)BufImpStore, 10, (u8*)&ComData.impe_resp_cnt, (u8*)&GetRespBia);
		//Resp_TX_Proc((PSTR_DATA_T)BufWtStore, 4);
		//Resp_TX_Proc((PSTR_DATA_T)BufAdcStore, 6);
		//Resp_TX_Proc((PSTR_DATA_T)BufVerStore, 5);
		//Resp_TX_Proc((PSTR_DATA_T)BufRespStore, 2);
	}
}



void CommChan_Proc(void)
{
	if(gv8u_uart_rxnoack_count > 5)
	{
		CommGetFrame(&CommBufCb);
		gv8u_uart_rxnoack_count = 0;
		UartRxNum = 0; 
		ClearFifo(CommBufCb.rx_buf, UART_RXLEN_MAX);
	}
	
	AndroidDown_Proc();

	//先发相应，响应为单独类型
	if(ComData.resp)
	{
		ComData.resp = 0;
		UploadResp();
	}

	if(weight_uponce)
	{
		weight_uponce = 0;
		ComData.wt_resp_cnt = 0;
		GetRespWt = 0;
		RespTimerCnt = 0;   //第一次上传数据的地方清零计时
		UploadWhight();
	}
	
	if(impedance_uponce)
	{
		impedance_uponce = 0;
		ComData.impe_resp_cnt= 0;
		GetRespBia = 0;
		RespTimerCnt = 0;
		CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufImpStore, 10);
	}
	if(adc_uponce)
	{
		adc_uponce = 0;
		UploadAdc();
	}
	if(get_version)
	{
		get_version = 0;
		UploadVersion();
	}

	CommDTX_Proc();

	
	/*
	//Terminal_Proc();
	if(CommGetFrame(&CommBufCb))
	{
		if(gbv_UartRxSuccess)
		{
			ClearFifo(CommBufCb.tx_buf, UART_RXLEN_MAX);
			gbv_UartRxSuccess = 0;
		}

	}
	else
	{
		lu8v_ProtocolRxBufoffset =0;
		gbv_UartRxSuccess = 0;
	}
	*/

}


//函数中无法完成指针初始化。编译器优化掉了？？
//编译器无法识别自定义函数指针。。。


void Comm_Init(void)
{
	g_CommCallBackEnable = TRUE;
	CommBufCb.tx_buf = tx_buffer;
	CommBufCb.rx_buf = rx_buffer;
    // InitCommBuf((PCOMM_BUF_T)&CommBufCb, gv8u_ext_uart_rxdata, gv8u_ext_uart_rxdata);   
    MemSet_L((u8*)tx_buffer, 0, sizeof(tx_buffer));
    MemSet_L((u8*)rx_buffer, 0, sizeof(rx_buffer));
	adc_trace = 0;
	weight_trace = 0;
	heart_trace = 0;
	ComData.s_port = DEVICE_ANDROID_BOARD;
	ComData.d_port = DEVICE_HT_WEIGHT;
	//CommSetCallBack((u32)CommChan_Proc);// 安装10ms定时器回调

}




