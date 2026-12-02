#include "common.h"
#include "uart.h"
#include "BH66F26x0_sys.h"
#include "typedef.h"
#include "communicate.h"

//------------------------------特别注意-----------demo code 测试全身??左半??---------------------
volatile unsigned int RxTwoLlegs;
volatile unsigned int RxleftWholeBody;
volatile unsigned int RxRightWholeBody;
volatile unsigned int RxRightRam;
volatile unsigned int RxRightLEG;
volatile unsigned int RxTwoRarm;
volatile unsigned int RxleftRarm;
volatile unsigned int RxleftLEG;
//----------------------------------------------------------------

volatile unsigned int iTest;
 
void main()
{
	//判斷是否為上電復位或者非正常情況下的復位
	//如果是上電復位，執行上電復位初始化，反之執行WDT溢出初始??
	if (_to == 0 || _pdf ==0)
	{
		fun_SysPowerOnInit();		 // 上電復位初始??
		fun_BodyFatScalesSDK_PowerOn();

		CalibrationFlag  = 1;
	
		wakeup_android = 1;
		wakedown_android = 0;

		Comm_Init();
		fun_uart_init();

		UploadStart();

		BHSDKState = ENTER_WEIGHT_NORMAL;
		SDKWeight.flag.b.IsNeedTare = 1;			// 上電重量默認??kg	

	}
	else
	{
		//WDT溢出復位初始??
		// 進入自動喚醒判斷
		GCC_CLRWDT();
	}

	while(1)
	{	
		GCC_CLRWDT();
		fun_BodyFatScalesSDK();

		CommChan_Proc();
		FootCheck_Poll();
/*		Trace_Proc();*/
		
		iTest= (unsigned int)BHSDKState;

		// 稱重顯示控制
		switch (BHSDKState)
		{
//*****************进入体重模式*****************
		case STATE_WEIGHT_PREPARE:		
			wakeup_android = 1;//防止未进入下称状态??
			break;
		case STATE_WEIGHT_NOLOAD:
			wakeup_android = 1;//防止未进入下称状态??
			break;
		case STATE_WEIGHT_LOADUP://ljl 上称
			AndroidWake_Proc();			
			break;
		case STATE_WEIGHT_LOADOK://ljl 称重结束	
			UploadWhight();		
			BHSDKState = ENTER_WEIGHT_NORMAL;
			wakeup_android = 1;
			break;
		case STATE_WEIGHT_LOADDOWN: //ljl 下称
			AndroidDown_Proc();			
			break;
		case STATE_WEIGHT_OVERLOAD:
			wakeup_android = 1; 
			break;
		
//***************** 阻抗模式是需要自己進入??****************
		case STATE_IMPEDANCE_REFERENCE1:
			break;		
		case STATE_IMPEDANCE_REFERENCE2:
			break;		
		case STATE_IMPEDANCE_CHECKBODY:
			break;
		case STATE_IMPEDANCE_RX:
			break;
		case STATE_IMPEDANCE_FINISH:
			
			break;
		case STATE_AUTOON_FASTMODE:
		    break;
		case STATE_AUTOON_SLOWMODE:
			break;
		case STATE_AUTOON_PASS:
			break;
		case STATE_AUTOON_FAIL: 		
			GCC_HALT();
			break;					
//*******************手动标定??*******************************			
		case STATE_WEIGHT_CAL0:
			CalibrationReslut_ljl(0x00);
			//F0 09 01 11 00 51 F3 71 F1
			break;
		case STATE_WEIGHT_CAL1:
			CalibrationReslut_ljl(0x01);
			break;
		case STATE_WEIGHT_CAL2:
			CalibrationReslut_ljl(0x02);
			break;
		case STATE_WEIGHT_CAL3:
			CalibrationReslut_ljl(0x03);
			break;
//********************体重校准结果*****************************
		case STATE_WEIGHT_CALPASS:
			CalibrationReslut_ljl(0x04);
			break;
		case STATE_WEIGHT_CALFAIL:	// 標定失敗
			CalibrationReslut_ljl(0x05);
			break;	
		case  STATE_SDK_NONE:
			GCC_CLRWDT();
			break;
		default:
			break;
		}
			

		if(get_two_arms)
		{
			switch (get_two_arms_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_TWOARMS;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_two_arms_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_two_arms();
				  get_two_arms_step = 3;	
				}
				break;	
			case 3:	
                  CommSendFrame_get_test(0x22, two_arms[0],two_arms[1],two_arms[2],two_arms[3],two_arms[4],two_arms[5]);
				  get_two_arms_step = 4;			
				break;											
			case 4:	
                  get_two_arms=0;
				  get_two_arms_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_left_leg)
		{
			switch (get_left_leg_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_LEFTLEG;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_left_leg_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_left_leg();
				  get_left_leg_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x24, left_leg[0],left_leg[1], left_leg[2],left_leg[3], left_leg[4],left_leg[5]);
				  get_left_leg_step = 4;			
				break;											
			case 4:	
                  get_left_leg=0;
				  get_left_leg_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_right_leg)
		{
			switch (get_right_leg_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_RIGHTLEG;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_right_leg_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_right_leg();
				  get_right_leg_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x26, right_leg[0],right_leg[1], right_leg[2],right_leg[3], right_leg[4],right_leg[5]);
				  get_right_leg_step = 4;			
				break;											
			case 4:	
                  get_right_leg=0;
				  get_right_leg_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}	
		if(get_left_arm)
		{
			switch (get_left_arm_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_LEFTARM;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_left_arm_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_left_arm();
				  get_left_arm_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x28, left_arm[0],left_arm[1], left_arm[2],left_arm[3], left_arm[4],left_arm[5]);
				  get_left_arm_step = 4;			
				break;											
			case 4:	
                  get_left_arm=0;
				  get_left_arm_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_right_arm)
		{
			switch (get_right_arm_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_RIGHTARM;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_right_arm_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_right_arm();
				  get_right_arm_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x30, right_arm[0],right_arm[1], right_arm[2],right_arm[3], right_arm[4],right_arm[5]);
				  get_right_arm_step = 4;			
				break;											
			case 4:	
                  get_right_arm=0;
				  get_right_arm_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}		

//**************************************************************************//
		if(get_left_body)
		{
			switch (get_left_body_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_LEFTBODY;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_left_body_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_left_body();
				  get_left_body_step = 3;	
				}
				break;	
			case 3:	
                  CommSendFrame_get_test(0x34, left_body[0],left_body[1], left_body[2],left_body[3], left_body[4],left_body[5]);
				  get_left_body_step = 4;			
				break;											
			case 4:	
                  get_left_body=0;
				  get_left_body_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_right_body)
		{
			switch (get_right_body_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_RIGHTBODY;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_right_body_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_right_body();
				  get_right_body_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x36, right_body[0],right_body[1], right_body[2],right_body[3], right_body[4],right_body[5]);
				  get_right_body_step = 4;			
				break;											
			case 4:	
                  get_right_body=0;
				  get_right_body_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_left_arm_right_leg)
		{
			switch (get_left_arm_right_leg_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_LEFTRAMANDRIGHTLEG;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_left_arm_right_leg_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_left_arm_right_leg();
				  get_left_arm_right_leg_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x38, left_arm_right_leg[0],left_arm_right_leg[1], left_arm_right_leg[2],left_arm_right_leg[3], left_arm_right_leg[4],left_arm_right_leg[5]);
				  get_left_arm_right_leg_step = 4;			
				break;											
			case 4:	
                  get_left_arm_right_leg=0;
				  get_left_arm_right_leg_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}	
		if(get_right_arm_left_leg)
		{
			switch (get_right_arm_left_leg_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_RIGHTRAMANDLEFTLEG;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_right_arm_left_leg_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_right_arm_left_leg();
				  get_right_arm_left_leg_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x40, right_arm_left_leg[0],right_arm_left_leg[1], right_arm_left_leg[2],right_arm_left_leg[3], right_arm_left_leg[4],right_arm_left_leg[5]);
				  get_right_arm_left_leg_step = 4;			
				break;											
			case 4:	
                  get_right_arm_left_leg=0;
				  get_right_arm_left_leg_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
		if(get_two_legs)
		{
			switch (get_two_legs_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_TWOLEGS;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_two_legs_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_two_legs();
				  get_two_legs_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x42, two_legs[0],two_legs[1], two_legs[2],two_legs[3], two_legs[4],two_legs[5]);
				  get_two_legs_step = 4;			
				break;											
			case 4:	
                  get_two_legs=0;
				  get_two_legs_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}

		if(get_trunk)
		{
			switch (get_trunk_step)
			{
			case 1:	
			    SDKImpedance.Channel= IMPEDANCE_CHANNEL_TRUNK;	
			    BHSDKState = ENTER_IMPEDANCE;				
				get_trunk_step = 2;
				break;
			case 2:	
				if(BHSDKState==STATE_IMPEDANCE_FINISH)
				{
				  Impedance_get_trunk();
				  get_trunk_step = 3;	
				}
				break;								
			case 3:	
                  CommSendFrame_get_test(0x44, trunk[0],trunk[1], trunk[2],trunk[3], trunk[4],trunk[5]);
				  get_trunk_step = 4;			
				break;											
			case 4:	
                  get_trunk=0;
				  get_trunk_step = 0;
				  BHSDKState = ENTER_WEIGHT_NORMAL;				
				break;																		
			}			
		}
	}

}
