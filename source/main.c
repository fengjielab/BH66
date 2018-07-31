//asm (" message' **************************************************** ' ");
//asm (" message' *       2017 BY BEST HEALTH ELECTRONIC INC         * ' ");
//asm (" message' *__________________________________________________* ' ");
//asm (" message' *      PROJECT NAME :  BH66F26x0_SDK_DemoCode      * ' ");
//asm (" message' *           MCU     :   BH66F2650/BH66F2660        * ' ");
//asm (" message' *      CFG  Version :     1.8/1.2                  * ' ");
//asm (" message' *      IDE  Version :      7.95                    * ' ");
//asm (" message' *      CODE Version :      1.3                     * ' ");
//asm (" message' **************************************************** ' ");

#include "common.h"
#include "uart.h"
#include "BH66F26x0_sys.h"
#include "typedef.h"
#include "communicate.h"






//------------------------------特别注意-----------demo code 测试全身为 左半侧 ---------------------
volatile unsigned char gu8v_Impedance_Test_Part;
volatile unsigned int RxTwoLlegs;
volatile unsigned int RxleftWholeBody;
volatile unsigned int RxRightWholeBody;
volatile unsigned int RxRightRam;
volatile unsigned int RxRightLEG;
volatile unsigned int RxTwoRarm;
volatile unsigned int RxleftRarm;
volatile unsigned int RxleftLEG;
//volatile unsigned int TimerImpedaceTestOutTime;
//----------------------------------------------------------------





void fun_Power_on_Mode_Select()
{
	
	CalibrationFlag  = 1;
	
	BHSDKState = ENTER_WEIGHT_NORMAL;
	SDKWeight.flag.b.IsNeedTare = 1;			// 上電重量默認為0kg

	SDKImpedance.Channel= IMPEDANCE_CHANNEL_TWOARMS;	
	wakeup_android = 1;
	//get_version = 1;

	
	Vertab.Major_Version_Number = Major_Version;
	Vertab.Minor_Version_Number = Minor_Version;
	Vertab.Build_Number = Build_Version;
}



void main()
{
	//判斷是否為上電復位或者非正常情況下的復位
	//如果是上電復位，執行上電復位初始化，反之執行WDT溢出初始化
	if (_to == 0 || _pdf ==0)
	{
		fun_SysPowerOnInit();		 // 上電復位初始化
		fun_BodyFatScalesSDK_PowerOn();

		fun_Power_on_Mode_Select();

		Comm_Init();
		fun_uart_init();
		//PowerOnUartTx();	
		UploadStart();

	}
	else
	{
		//WDT溢出復位初始化
		// 進入自動喚醒判斷
		GCC_CLRWDT();
	}
	
	//主循環
	while(1)
	{	
		GCC_CLRWDT();
		fun_BodyFatScalesSDK();

		CommChan_Proc();
		Trace_Proc();
		
		
		// 稱重顯示控制
		switch (BHSDKState)
		{
		case STATE_WEIGHT_PREPARE: 		
			wakeup_android = 1;//防止未进入下称状态。
			break;
		case STATE_WEIGHT_NOLOAD:
			wakeup_android = 1;//防止未进入下称状态。
			break;
		case STATE_WEIGHT_LOADUP:
			AndroidWake_Proc();
			break;
		case STATE_WEIGHT_LOADOK: 	
			break;
		case STATE_WEIGHT_LOADFIX://
			break;
		case STATE_WEIGHT_LOADDOWN: 
			wakeup_android = 1;
			break;
		case STATE_WEIGHT_OVERLOAD:
			wakeup_android = 1;
			break;
		// 阻抗模式是需要自己進入的
		case STATE_IMPEDANCE_REFERENCE1:
			//print_cali(Cali_CAL0, Flag_200ms);
			//break;
		case STATE_IMPEDANCE_REFERENCE2:
			//print_cali(Cali_CAL1, Flag_200ms);
			//break;
		case STATE_IMPEDANCE_CHECKBODY:
			//print_cali(Cali_CAL2, Flag_200ms);
			break;
		case STATE_IMPEDANCE_RX:
			//print_cali(Cali_CAL3, Flag_200ms);
			break;
		case STATE_IMPEDANCE_FINISH:
			//print_cali(Cali_CAL3, Flag_200ms);
			UploadImpedance();					
			//测完阻抗进入普通称重模式
			break;
		case STATE_AUTOON_FASTMODE:
		case STATE_AUTOON_SLOWMODE:
			break;
		case STATE_AUTOON_PASS:
			break;
		case STATE_AUTOON_FAIL:			
			GCC_HALT();
			break;
//*******************手动标定用********************************			
		case STATE_WEIGHT_CAL0:
			print_cali(Cali_CAL0, Flag_200ms);
			break;
		case STATE_WEIGHT_CAL1:
			print_cali(Cali_CAL1, Flag_200ms);
			break;
		case STATE_WEIGHT_CAL2:
			print_cali(Cali_CAL2, Flag_200ms);
			break;
		case STATE_WEIGHT_CAL3:
			print_cali(Cali_CAL3, Flag_200ms);
			break;
//*************************************************************
		case STATE_WEIGHT_CALPASS:
			CalibrationSuccess();
			break;
		case STATE_WEIGHT_CALFAIL:	// 標定失敗
			CalibrationFail();
			break;	
//*************************************************************
		case STATE_HEATRATE_PREPARE: // 心率測量中			
			//heartrate_pro();
			break;
		case STATE_HEATRATE_UPDATE:	// 有心率數據更新,此時可以讀取數據
			break;
		case  STATE_SDK_NONE:
			GCC_CLRWDT();
			break;
		default:
			break;
		}		

	}

}
