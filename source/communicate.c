#include "typedef.h"
#include "bsp_misc.h"
#include "communicate.h"
#include "BH66F2650.h"
#include "cmdmsg.h"
#include "BH66F26x0_Sys.h"
#include "bodyfat_r.h"
#include "uart.h"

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

volatile u16 RespTimerCnt;
volatile u16 TimeOnTrace;

volatile  u8 EventResp;

volatile u8 GetRespWt;
volatile u8 GetRespBia;
volatile u8 GetRespWake;
volatile u8 GetRespSleep;
//*********************************************//
volatile u8 get_two_arms;
volatile u8 get_two_arms_step;
u8 two_arms[6];

volatile u8 get_left_leg;
volatile u8 get_left_leg_step;
u8 left_leg[6];

volatile u8 get_right_leg;
volatile u8 get_right_leg_step;
u8 right_leg[6];

volatile u8 get_left_arm;
volatile u8 get_left_arm_step;
u8 left_arm[6];

volatile u8 get_right_arm;
volatile u8 get_right_arm_step;
u8 right_arm[6];

//*********************************************//

volatile u8 get_left_body;
volatile u8 get_left_body_step;
u8 left_body[6];

volatile u8 get_right_body;
volatile u8 get_right_body_step;
u8 right_body[6];

volatile u8 get_left_arm_right_leg;
volatile u8 get_left_arm_right_leg_step;
u8 left_arm_right_leg[6];

volatile u8 get_right_arm_left_leg;
volatile u8 get_right_arm_left_leg_step;
u8 right_arm_left_leg[6];

volatile u8 get_two_legs;
volatile u8 get_two_legs_step;
u8 two_legs[6];

volatile u8 get_trunk;
volatile u8 get_trunk_step;
u8 trunk[6];
//*********************************************//


VERSION Vertab;
COM_DATA_T ComData;


u8 BufWakeStore[2];
u8 BufDownStore[2];
u8 BufImpStore[10];
u8 BufWtStore[4];
u8 BufAdcStore[6];
u8 BufVerStore[5];
u8 BufRespStore[2];

void CommSendFrame_ljl(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8 data)
{
	u8 i = 0;
	u16 crc = 0;

	pCommBuf->tx_len = 6;
	pCommBuf->tx_buf[i++] = FRAMEHEAD;
	pCommBuf->tx_buf[i++] = pCommBuf->tx_len;	

	pCommBuf->tx_buf[i++] = data;
	
	crc = Cal_CrcHL((u8*)&(pCommBuf->tx_buf[0]), (pCommBuf->tx_len)- 3);
	pCommBuf->tx_buf[i++] = (u8)crc;
	pCommBuf->tx_buf[i++] = (u8)(crc >> 8);
	pCommBuf->tx_buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(pCommBuf->tx_buf, pCommBuf->tx_len);
}

void CommSendFrame_ljl_report(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8 data_l, u8 data_h, u8 data_cmd)
{
	u8 i = 0;
	u16 crc = 0;

	pCommBuf->tx_len = 8;
	pCommBuf->tx_buf[i++] = FRAMEHEAD;
	pCommBuf->tx_buf[i++] = pCommBuf->tx_len;	

	pCommBuf->tx_buf[i++] = data_cmd;
	
	pCommBuf->tx_buf[i++] = data_l;
	pCommBuf->tx_buf[i++] = data_h;
	
	crc = Cal_CrcHL((u8*)&(pCommBuf->tx_buf[0]), (pCommBuf->tx_len)- 3);
	pCommBuf->tx_buf[i++] = (u8)crc;
	pCommBuf->tx_buf[i++] = (u8)(crc >> 8);
	pCommBuf->tx_buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(pCommBuf->tx_buf, pCommBuf->tx_len);
}

void CommSendFrame_ljl_report_addm(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8 data_l, u8 data_h,  u8 data_rx8, u8 data_rx16,  u8 data_rx24, u8 data_rx32, u8 data_cmd)
{
	u8 i = 0;
	u16 crc = 0;

	pCommBuf->tx_len = 12;
	pCommBuf->tx_buf[i++] = FRAMEHEAD;
	pCommBuf->tx_buf[i++] = pCommBuf->tx_len;	

	pCommBuf->tx_buf[i++] = data_cmd;
	
	pCommBuf->tx_buf[i++] = data_l;
	pCommBuf->tx_buf[i++] = data_h;

	pCommBuf->tx_buf[i++] = data_rx8;
	pCommBuf->tx_buf[i++] = data_rx16;
	pCommBuf->tx_buf[i++] = data_rx24;
	pCommBuf->tx_buf[i++] = data_rx32;
	
	crc = Cal_CrcHL((u8*)&(pCommBuf->tx_buf[0]), (pCommBuf->tx_len)- 3);
	pCommBuf->tx_buf[i++] = (u8)crc;
	pCommBuf->tx_buf[i++] = (u8)(crc >> 8);
	pCommBuf->tx_buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(pCommBuf->tx_buf, pCommBuf->tx_len);
}

void CommSendFrame_get_test(u8 cmd,u8 data_1, u8 data_2,u8 data_3, u8 data_4, u8 data_5, u8 data_6)
{
	u8 i = 0;
    u8 buf[10];
    
	buf[i++] = FRAMEHEAD;
	buf[i++] = 10;	
	buf[i++] = cmd;
	
	buf[i++] = data_1;
	buf[i++] = data_2;
	buf[i++] = data_3;
	buf[i++] = data_4;
	buf[i++] = data_5;
	buf[i++] = data_6;
	
	buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(buf, 10);
				
}
void CommSendFrame_get_weight_test()
{
	u8 i = 0;	
    u8 buf[10];
    
	buf[i++] = FRAMEHEAD;
	buf[i++] = 8;	
	buf[i++] = 0x16;

	buf[i++] = (u8)SDKWeight.DataCurrent;
	buf[i++] = (u8)(SDKWeight.DataCurrent >> 8);
	
	buf[i++] = 0;
	buf[i++] = 0;
	buf[i++] = FRAMETAIL;
	Urat_Tx_Buf(buf, 8);	
}

void InitCommBuf(PCOMM_BUF_T pCommBuf, u8* rx_buf, u8*tx_buf)
{
	pCommBuf->rx_buf = rx_buf;
	pCommBuf->tx_buf = tx_buf;
	
}

void UploadStart()
{
	BufDownStore[0] = DISINTERACTIVE_MODE;
	BufDownStore[1] = EVENT_START_BH66;

	CommSendFrame_ljl((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, 0x01);
}


void UploadWake()
{
	BufWakeStore[0] = DISINTERACTIVE_MODE;
	BufWakeStore[1] = EVENT_WAKEUP_WT;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufWakeStore, 2);
}

void UploadSleep()
{
	BufDownStore[0] = DISINTERACTIVE_MODE;
	BufDownStore[1] = EVENT_SLEEP_WT;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufDownStore, 2);
}

void UploadWhight()
{
	u16 PresentWt;
	PresentWt = SDKWeight.DataCurrent;
	BufWtStore[0] = DISINTERACTIVE_MODE;
	BufWtStore[1] = EVENT_SEND_WEIGHT;
	BufWtStore[2] = (u8)PresentWt;
	BufWtStore[3] = (u8)(PresentWt >> 8);

	CommSendFrame_ljl_report((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8)PresentWt, (u8)(PresentWt >> 8), 0x16);

}

void UploadAdc()
{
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
void UploadHeart()
{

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
	BufImpStore[0] = DISINTERACTIVE_MODE;
	BufImpStore[1] = EVENT_SEND_BFP;
	BufImpStore[2] = HT_ENCRY_BH66;
	BufImpStore[3] = HT_TOW_ARMS;
	BufImpStore[4] = (u8)PresentAdc;
	BufImpStore[5] = (u8)(PresentAdc >> 8);
	BufImpStore[6] = (u8)Body_Rx;
	BufImpStore[7] = (u8)(Body_Rx >> 8);
	BufImpStore[8] = (u8)(Body_Rx >> 16);
	BufImpStore[9] = (u8)(Body_Rx >> 24);

	CommSendFrame_ljl_report_addm((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, 
								   (u8)PresentAdc, (u8)(PresentAdc >> 8),
								   (u8)Body_Rx, (u8)(Body_Rx >> 8), (u8)(Body_Rx >> 16), (u8)(Body_Rx >> 24), 0x18);
}


void Impedance_get_two_arms()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;	
    FUN_GETBODYRX(PresentAdc);
    
	two_arms[0] = (u8)Body_Rx;
	two_arms[1] = (u8)(Body_Rx >> 8);
	two_arms[2] = (u8)(Body_Rx >> 16);
	two_arms[3] = (u8)(Body_Rx >> 24);	
	two_arms[4] = (u8)PresentAdc;
	two_arms[5] = (u8)(PresentAdc >> 8);
		
}
void Impedance_get_left_leg()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	left_leg[0] = (u8)Body_Rx;
	left_leg[1] = (u8)(Body_Rx >> 8);
	left_leg[2] = (u8)(Body_Rx >> 16);
	left_leg[3] = (u8)(Body_Rx >> 24);	
	left_leg[4] = (u8)PresentAdc;
	left_leg[5] = (u8)(PresentAdc >> 8); 	
}
void Impedance_get_right_leg()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	right_leg[0] = (u8)Body_Rx;
	right_leg[1] = (u8)(Body_Rx >> 8);
	right_leg[2] = (u8)(Body_Rx >> 16);
	right_leg[3] = (u8)(Body_Rx >> 24);		
	right_leg[4] = (u8)PresentAdc;
	right_leg[5] = (u8)(PresentAdc >> 8); 
}
void Impedance_get_left_arm()
{
	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	left_arm[0] = (u8)Body_Rx;
	left_arm[1] = (u8)(Body_Rx >> 8);
	left_arm[2] = (u8)(Body_Rx >> 16);
	left_arm[3] = (u8)(Body_Rx >> 24);
	left_arm[4] = (u8)PresentAdc;
	left_arm[5] = (u8)(PresentAdc >> 8); 	
   	
}
void Impedance_get_right_arm()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;	
    FUN_GETBODYRX(PresentAdc);
    
	right_arm[0] = (u8)Body_Rx;
	right_arm[1] = (u8)(Body_Rx >> 8);
	right_arm[2] = (u8)(Body_Rx >> 16);
	right_arm[3] = (u8)(Body_Rx >> 24);		
	right_arm[4] = (u8)PresentAdc;
	right_arm[5] = (u8)(PresentAdc >> 8); 	
}


void Impedance_get_left_body()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;	
    FUN_GETBODYRX(PresentAdc);
    
	left_body[0] = (u8)Body_Rx;
	left_body[1] = (u8)(Body_Rx >> 8);
	left_body[2] = (u8)(Body_Rx >> 16);
	left_body[3] = (u8)(Body_Rx >> 24);		
	left_body[4] = (u8)PresentAdc;
	left_body[5] = (u8)(PresentAdc >> 8); 	
}
void Impedance_get_right_body()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	right_body[0] = (u8)Body_Rx;
	right_body[1] = (u8)(Body_Rx >> 8);
	right_body[2] = (u8)(Body_Rx >> 16);
	right_body[3] = (u8)(Body_Rx >> 24);		
	right_body[4] = (u8)PresentAdc;
	right_body[5] = (u8)(PresentAdc >> 8); 	 	
}
void Impedance_get_left_arm_right_leg()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	left_arm_right_leg[0] = (u8)Body_Rx;
	left_arm_right_leg[1] = (u8)(Body_Rx >> 8);
	left_arm_right_leg[2] = (u8)(Body_Rx >> 16);
	left_arm_right_leg[3] = (u8)(Body_Rx >> 24);	
	left_arm_right_leg[4] = (u8)PresentAdc;
	left_arm_right_leg[5] = (u8)(PresentAdc >> 8); 	
}
void Impedance_get_right_arm_left_leg()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;
    FUN_GETBODYRX(PresentAdc);
    
	right_arm_left_leg[0] = (u8)Body_Rx;
	right_arm_left_leg[1] = (u8)(Body_Rx >> 8);
	right_arm_left_leg[2] = (u8)(Body_Rx >> 16);
	right_arm_left_leg[3] = (u8)(Body_Rx >> 24);	
	right_arm_left_leg[4] = (u8)PresentAdc;
	right_arm_left_leg[5] = (u8)(PresentAdc >> 8);	    	
}
void Impedance_get_two_legs()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;	
    FUN_GETBODYRX(PresentAdc);
    
	two_legs[0] = (u8)Body_Rx;
	two_legs[1] = (u8)(Body_Rx >> 8);
	two_legs[2] = (u8)(Body_Rx >> 16);
	two_legs[3] = (u8)(Body_Rx >> 24);		
	two_legs[4] = (u8)PresentAdc;
	two_legs[5] = (u8)(PresentAdc >> 8);
}
void Impedance_get_trunk()
{

	u16 PresentAdc;
	PresentAdc = SDKImpedance.Data;	
    FUN_GETBODYRX(PresentAdc);
    
	trunk[0] = (u8)Body_Rx;
	trunk[1] = (u8)(Body_Rx >> 8);
	trunk[2] = (u8)(Body_Rx >> 16);
	trunk[3] = (u8)(Body_Rx >> 24);		
	trunk[4] = (u8)PresentAdc;
	trunk[5] = (u8)(PresentAdc >> 8);
}
void UploadVersion()
{	
	BufVerStore[0] = DISINTERACTIVE_MODE;
	BufVerStore[1] = EVENT_SEND_VERSION;
	BufVerStore[2] = Vertab.Major_Version_Number;
	BufVerStore[3] = Vertab.Minor_Version_Number;
	BufVerStore[4] = Vertab.Build_Number;
	CommSendFrame((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, (u8*)BufVerStore, 5);
}

void UploadResp()
{
	BufRespStore[0] = DISINTERACTIVE_MODE;
	BufRespStore[1] = EventResp;  //发送具体响应事??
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
			CommSendFrame_ljl((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, 0x11);
		}
	}
}

void AndroidDown_Proc()
{
	if(wakedown_android == 1)
	{
		if(SDKWeight.DataCurrent < WakeWeight)	
		{
			wakeup_android = 1;//zwg
			wakedown_android = 0;
			ComData.sleep_resp_cnt = 0;
			GetRespSleep = 0;
			RespTimerCnt = 0;

			CommSendFrame_ljl((PCOMM_BUF_T)&CommBufCb, (PCOM_DATA_T)&ComData, 0x12);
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
			Urat_Tx_Buf(buf, 2);    
	}
	
}


void PowerOnUartTx(PCOM_DATA_T pmsg)
{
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
	ComDataCopy((PCOM_DATA_T)&ComData, pmsg);

	if(pmsg->d_port == DEVICE_HT_WEIGHT || DEVICE_HT_BODY_FAT|| DEVICE_ALL)
	{
		switch(pmsg->event)
			{
				case EVENT_GET_VERSION:
					 get_version = 1;
					 break;
				case EVENT_GET_WEIGHT:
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



/* 0x45 request; 0x46 response with status at byte 3. */
enum {
    FOOT_OK, FOOT_HIGH, FOOT_NO_CONTACT, FOOT_UNSTABLE, FOOT_TIMEOUT, FOOT_BUSY
};
unsigned char footCheckAttempt;
static u8 footCheckStarted;
static u16 previousFootError;

static void FootCheck_Report(u8 status)
{
    CommSendFrame_get_test(0x46, status, 0, 0, 0, 0, 0);
}

static void FootCheck_Start(void)
{
    footCheckStarted = gu8v_HaltTime;
    SDKImpedance.Channel = IMPEDANCE_CHANNEL_TWOLEGS;
    BHSDKState = ENTER_IMPEDANCE;
}

void FootCheck_Poll(void)
{
    u16 result;
    u8 status;
    if (!footCheckAttempt)
        return;
    if (BHSDKState == STATE_IMPEDANCE_FINISH) {
        result = SDKImpedance.Data;
        if (result == 0xFFF2 || result == 0xFFFF) {
            if (footCheckAttempt == 1) {
                previousFootError = result;
                footCheckAttempt = 2;
                FootCheck_Start();
                return;
            }
            if (previousFootError != result)
                status = FOOT_UNSTABLE;
            else
                status = result == 0xFFF2 ? FOOT_HIGH : FOOT_NO_CONTACT;
        } else {
            status = (result == 0 || result == 0xFFF1) ? FOOT_UNSTABLE : FOOT_OK;
        }
    } else if ((u8)(gu8v_HaltTime - footCheckStarted) >= 12) {
        status = FOOT_TIMEOUT;  /* nominal six seconds per attempt */
    } else {
        return;
    }
    footCheckAttempt = 0;
    BHSDKState = ENTER_WEIGHT_NORMAL;
    FootCheck_Report(status);
}

void UnpackRxData_ljl_cmd(u8 pmsg)
{
	if (pmsg == 0x45) {
        if (footCheckAttempt)
            return;  /* retransmission, original reply still pending */
        if (BHSDKState < ENTER_WEIGHT_NORMAL || BHSDKState > STATE_WEIGHT_OVERLOAD ||
            get_two_arms || get_left_leg || get_right_leg || get_left_arm ||
            get_right_arm || get_left_body || get_right_body || get_left_arm_right_leg ||
            get_right_arm_left_leg || get_two_legs || get_trunk) {
            FootCheck_Report(FOOT_BUSY);
            return;
        }
        footCheckAttempt = 1;
        FootCheck_Start();
        return;
    }
    if (footCheckAttempt && (pmsg == 0x31 ||
        (pmsg >= 0x21 && pmsg <= 0x29 && (pmsg & 1)) ||
        (pmsg >= 0x33 && pmsg <= 0x43 && (pmsg & 1)))) {
        /* A normal request takes ownership; never run it at 5 kHz. */
        footCheckAttempt = 0;
        BHSDKState = ENTER_WEIGHT_NORMAL;
        FootCheck_Report(FOOT_BUSY);
    }
    switch(pmsg)
	{
		case 0x15:
             CommSendFrame_get_weight_test();
			 break;
			 
		//all body
		case 0x17:

			 break;	
			 
		//two_arms
		case 0x21:
             get_two_arms=1;
             get_two_arms_step=1;
			 break;	
		//left_leg
		case 0x23:
             get_left_leg=1;
             get_left_leg_step=1;
			 break;	
		//right_leg
		case 0x25:
             get_right_leg=1;
             get_right_leg_step=1;
			 break;				 			 			 
		//left_arm
		case 0x27:
             get_left_arm=1;
             get_left_arm_step=1;
			 break;				 
		//right_arm
		case 0x29:
             get_right_arm=1;
             get_right_arm_step=1;
			 break;				 
			 
			 	 		 			 
		//校准
	    case 0x31:
			 BHSDKState = ENTER_WEIGHT_CAL;
			 SDKWeight.flag.b.IsNeedTare = 1;	
			 break;
			 
			 
		//量測左全身阻抗
		case 0x33:
             get_left_body=1;
             get_left_body_step=1;
			 break;	
		//量測右全身阻抗
		case 0x35:
             get_right_body=1;
             get_right_body_step=1;
			 break;	
		//量測左手右腳
		case 0x37:
             get_left_arm_right_leg=1;
             get_left_arm_right_leg_step=1;
			 break;				 			 			 
		//量測右手左腳
		case 0x39:
             get_right_arm_left_leg=1;
             get_right_arm_left_leg_step=1;
			 break;				 
		//量測雙腳阻抗
		case 0x41:
             get_two_legs=1;
             get_two_legs_step=1;
			 break;				 

		//量測雙腳阻抗
		case 0x43:
             get_trunk=1;
             get_trunk_step=1;
			 break;	
			 			 
		default:
			 break;	
		}		
}

u8 CommGetFrame(PCOMM_BUF_T pCommBuf)
{

	pCommBuf->rx_len = pCommBuf->rx_buf[1];
	if(pCommBuf->rx_len >= RX_BUF_SIZE )
	{
		return 0;
	}
	if(pCommBuf->rx_buf[0] == FRAMEHEAD && pCommBuf->rx_buf[pCommBuf->rx_len -1] == FRAMETAIL)
	{		

		UnpackRxData_ljl_cmd(pCommBuf->rx_buf[2]);

		return 1;	
	}
}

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


void CalibrationSuccess()
{
	u8 buf[6];
	if (CalibrationFlag)
	{
		CalibrationFlag = 0;
		buf[0] = 0xF0;
		buf[1] = 0x32;
		buf[2] = 0x04;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0xF1;
		Urat_Tx_Buf(buf, 6);		
	}

	
}
void CalibrationFail()
{
	u8 buf[6];
	if (CalibrationFlag)
	{
		CalibrationFlag = 0;
		buf[0] = 0xF0;
		buf[1] = 0x32;
		buf[2] = 0x05;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0xF1;
		Urat_Tx_Buf(buf, 6);		
	}

}
void CalibrationReslut_ljl(u8 data)
{
	u16 crc;
	u8 buf[7];
	
	buf[0] = FRAMEHEAD;
	buf[1] = 7;	
	buf[2] = 0x32;	
	buf[3] = data;
	crc = Cal_CrcHL((u8*)&(buf[0]), 4);
	buf[4] = (u8)crc;
	buf[5] = (u8)(crc >> 8);
	buf[6] = FRAMETAIL;
	Urat_Tx_Buf(buf, 7);		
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
				//在中断回调中完成剩余数据发??
				UartTxLen = rxcnt;
				_txr_rxr = tx_buffer[0];					
			}
		}
	}

}


void Resp_TX_Proc(PSTR_DATA_T pbuf, u8 len, u8 *respcnt, u8*RespTrue)
{

	if(pbuf->resp == INTERACTIVE_MODE)
	{	
		if(*RespTrue == 0 &&  *respcnt < 4)
		{
			*respcnt +=  1 ;	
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
	}
}



void CommChan_Proc(void)
{
	if(gv8u_uart_rxnoack_count > 5)
	{
		CommGetFrame(&CommBufCb);
		gv8u_uart_rxnoack_count = 0;
		UartRxNum = 0; 
		UartRxTag = 0;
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

}

void Comm_Init(void)
{
	g_CommCallBackEnable = TRUE;
	CommBufCb.tx_buf = tx_buffer;
	CommBufCb.rx_buf = rx_buffer;

    MemSet_L((u8*)tx_buffer, 0, sizeof(tx_buffer));
    MemSet_L((u8*)rx_buffer, 0, sizeof(rx_buffer));
	adc_trace = 0;
	weight_trace = 0;
	heart_trace = 0;
	ComData.s_port = DEVICE_ANDROID_BOARD;
	ComData.d_port = DEVICE_HT_WEIGHT;
}





