//___________________________________________________________________
//___________________________________________________________________
//  Copyright : 2017 BY HOLTEK SEMICONDUCTOR INC
//  File Name : sys_init.c
// Description: 系統初始化相關程序
//   Customer : Holtek Demo Code
//Targer Board: BH66F26X0
//     Note   :
//___________________________________________________________________
//___________________________________________________________________
#include "common.h"
#include "uart.h"
#include "BH66F26x0_sys.h"
volatile unsigned char gu8v_HaltTime ;
/********************************************************************
Function: Ram_Init
INPUT	:
OUTPUT	:
NOTE	:
********************************************************************/
static void fun_RamInit()
{
	_mp1h = 0;
	_mp1l = 0x80;
	while(_mp1h < RAMBANK)
	{
		for(_tblp = 0x00;_tblp < 128;_tblp++)
		{
			 _iar1 = 0;
			  _mp1l++;
		}
		_mp1l = 0x80;
		_mp1h++;
	}
}
/********************************************************************
Function: GPIO初始化
INPUT	: none
OUTPUT	: none
NOTE	: 所有IO config為輸入 存在問題
********************************************************************/
void  fun_GPIOPowerOnInit()
{
// PA0-Unused      PA1-LVDIN
// PA2-Unused      PA3-UNIT Select
// PA4-UNIT Select PA5-Uart-Tx
// PA6-Uart-Rx     PA7-BLE_State
	_pa   = 0B11111111;
	_pac  = 0B11111111;
	_papu = 0B11111111;	// BC7601 的IO设置太过多，为了方便移植，减少错误，所以單獨在 BC7601.h裡面設置 
	_pawu = 0B00000000;
	_pas0 = 0B00000000;
	_pas1 = 0B00000000;  //使用通用io开关呼吸灯pa5
// PB0-BLE prower  PB1-TEMP
// PB2-LEDCOM3     PB3-LEDCOM2
// PB4-Unused      PB5-Unused
// PB6-Unused      PB7-Unused
	_pb   = 0B00000000;
	_pbc  = 0B11111111;
	_pbpu = 0B11111111;
	_pbs0 = 0B00000000;
// PC0-LED_SEG      PC1-LED_SEG
// PC2-LED_SEG      PC3-LED_SEG
// PC4-LED_SEG      PC5-LED_SEG
// PC6-LED_SEG      PC7-LED_SEG
	_pc   = 0B00000000;
	_pcc  = 0B11111111;
	_pcpu = 0B11111111;
	_pcs0 = 0B00000000;
	_pcs1 = 0B00000000;
// PD0-Unused      PD1-Unused
// PD2-LED COM4    PD3-LED COM5
// PD4-Unused      PD5-Unused
// PD6-Unused      PD7-Unused
	_pd   = 0B11111111;
	_pdc  = 0B11111111;
	_pdpu = 0B11111111;
	//_pds0 = 0B00000000;
// PTP2I-Unused      PTP1I-Unused
// PTCK2PS-Unused    STCKPS-Unused
	_ifs0 = 0B00000000;
// SCSA-Unused      SDIA-Unused
// SCKA-Unused      RUnused
	//_ifs1 = 0B00000000;
	_sledc0 = 0xff;
	_sledc1 = 0xff;
}
/********************************************************************
Function: GPIO初始化
INPUT	: none
OUTPUT	: none
NOTE	: 所有IO config為輸出 
********************************************************************/
void  fun_GPIOPowerDownInit()
{
// PA0-Unused      PA1-LVDIN
// PA2-Unused      PA3-UNIT Select
// PA4-UNIT Select PA5-Uart-Tx
// PA6-Uart-Rx     PA7-BLE_State
	_pa   = 0B10000000;
	_pac  = 0B00000000;
	_papu = 0B00000000;			// BLE部分單獨在 BC7601.h裡面設置 
	_pawu = 0B00000000;
	_pas0 = 0B00000000;
	_pas1 = 0B00000000;
//	_pas1 = 0B00111100;   //uart 设置    
// PB0-BLE prower  PB1-TEMP
// PB2-LEDCOM3     PB3-LEDCOM2
// PB4-Unused      PB5-Unused
// PB6-Unused      PB7-Unused
	_pb   = 0B00000000;
	_pbc  = 0B00000000;
	_pbpu = 0B00000000;
	_pbs0 = 0B00000000;
// PC0-LED_SEG      PC1-LED_SEG
// PC2-LED_SEG      PC3-LED_SEG
// PC4-LED_SEG      PC5-LED_SEG
// PC6-LED_SEG      PC7-LED_SEG
	_pc   = 0B00000000;
	_pcc  = 0B00000000;
	_pcpu = 0B00000000;
	_pcs0 = 0B00000000;
	_pcs1 = 0B00000000;
// PD0-Unused      PD1-Unused
// PD2-LED COM4    PD3-LED COM5
// PD4-Unused      PD5-Unused
// PD6-Unused      PD7-Unused
	_pd   = 0B00000000;
	_pdc  = 0B00000000;
	_pdpu = 0B00000000;
	//_pds0 = 0B00000000;
// PTP2I-Unused      PTP1I-Unused
// PTCK2PS-Unused    STCKPS-Unused
	_ifs0 = 0B00000000;
// SCSA-Unused      SDIA-Unused
// SCKA-Unused      RUnused
	//_ifs1 = 0B00000000;
}
/********************************************************************
Function: 配置系統頻率
INPUT	: none
OUTPUT	: none
NOTE	: 適用HIRC±2%的IP 的 MCU
********************************************************************/
void fun_SysClockInit()
{
    #ifdef _HIRC_4M_
	_fhs   = 0;
	_hircc = 0x03;
	while (!_hircf);    // Wait HIRC Oscillator Stable
	#endif // _HIRC_4M_
    #ifdef _HIRC_8M_
        _fhs   = 0;
        _hircc = 0x05;
        while (!_hircf);    // Wait HIRC Oscillator Stable
    #endif // _HIRC_8M_
    #ifdef _HIRC_12M_
        _fhs   = 0;
        _hircc = 0x09;
        while (!_hircf);    // Wait HIRC Oscillator Stable
    #endif // _HIRC_12M_
    #ifdef _HXT_10M_BELOW_
        _pas11 = 1;         // SET PA4 TO OSC1
        _pas10 = 1;
        _pas07 = 1;         // SET PA4 TO OSC2
        _pas06 = 1;
        _fhs  = 1;
        _hxtc = 0x01;       // HXTM = 1，HXT Frequency<10MHz,HXT Oscillator Enable
        while (!_hxtf);     // Wait HXT Oscillator Stable
    #endif // _HXT_10M_BELOW_
    #ifdef _HXT_10M_OVER_
        _pas11 = 1;         // SET PA4 TO OSC1
        _pas10 = 1;
        _pas07 = 1;         // SET PA4 TO OSC2
        _pas06 = 1;
        _fhs  = 1;
        _hxtc = 0x05;       // HXTM = 1，HXT Frequency>10MHz,HXT Oscillator Enable
        while (!_hxtf);     // Wait HXT Oscillator Stable
    #endif // _HXT_10M_OVER_
    #ifdef _LXT_
        _pas01 = 1;			// SET PA0 TO LXT1
        _pas00 = 1;
        _pas05 = 1;			// SET PA2 TO LXT2
        _pas04 = 1;
        _fss   = 1;
        _lxten = 1;
        while (!_lxtf);     // Wait LXT Oscillator Stable
    #endif // _LXT_
    #ifdef _LIRC_
        _fss   = 0;
        _lxten = 0;
    #endif // _LIRC_
}
/********************************************************************
Function: MCU上電初始化
INPUT	:
OUTPUT	:
NOTE	:
********************************************************************/
void fun_SysPowerOnInit()
{
	//IAP not need	to init
	//EEPROM not need to init
	fun_GPIOPowerOnInit();	// GPIO
	fun_SysClockInit();	// Sys Clock
	fun_RamInit();		// RAM
	SETWDTTIME_500MS(); // WDT
	SETLVR_2_55V();		// LVR
	SETLVD_LVDIN();		// LVD
	// STM  unused
	// PTM0 unused
	// PTM1 unused
	SETPTM2_TIMER2MS();	// PTM2
	SETPTM2_ISRENABLE();
	SETTIMEBASE0_8MS();	// Timebase0
	SETTIMEBASE0_ENABLE();
	SETTIMEBASE1_500MS();// Timebase1
	SETTIMEBASE1_ENABLE();
	
	// SIM Unused
	// SPIA
	// UART
	// ADC
	// BodyFat
	//LVDIN
	//	SETLVD_ENABLE();
	//EMI 
	
}

/********************************************************************
Function: 關閉各個模塊進入HALT模式
INPUT	:
OUTPUT	:
NOTE	:
********************************************************************/
void fun_PowerDownInit()
{
	//IAP
	//EEPROM
	// Sys Clock
	// RAM
	SETWDTTIME_1000MS() // WDT For WeightAutoOn
	// LVR
	SETLVD_DISABLE()		// LVD	
	// STM  Unused
	// PTM0 Unused
	// PTM1 Unused
	SETPTM2_ISRDISABLE();	// PTM2
	//Timebasde
	SETTIMEBASE0_DISABLE();	// Timebase0
	SETTIMEBASE1_DISABLE(); // Timebase1
	// SIM Unused
	SET_INT1EDISABLE();
	// SPIA
//SET_SPIADISABLE();
	// MF0E
	// MF1E
	// MF2E
	// ADC
	SET_ADC_IN_DISABLE();
	// BodyFat SDK 设置
	fun_GPIOPowerDownInit();// GPIO
	gu8v_HaltTime = 0;
	SET_DAC_DSIABLE();
	SET_MF1E_DISABLE();
	SET_EMI_DISABEL();
}

	
//@------------外部中斷0入口函數--------------@
DEFINE_ISR(INT0_ISR, INT0_VECTOR)
{

}
//@------------外部中斷0入口函數--------------@
DEFINE_ISR(INT1_ISR, INT1_VECTOR)
{
//	gbv_data_recive_flag = 1;
}
//@-------MuFunction0 中斷入口函數------------@
// STM0 & PTM0 共用
DEFINE_ISR(MuFunction0_ISR, MuFunction0_VECTOR)
{
	//_ptm0af = 0;
}
//@------------ADC 中斷入口函數---------------@
//DEFINE_ISR(ADC_ISR, ADC_VECTOR)
//{
//
//}
//@----------Timebase0 中斷入口函數-----------@

extern volatile unsigned int  Led_Cnt;



//8ms
DEFINE_ISR(Timebase0_ISR, Timebase0_VECTOR)
{
	
	gv8u_uart_rxnoack_count++;

	Delay_8ms_flag++;	
	//Timebase2SLVDcheck++;
	//Timebase400msWeighting++;
	//Timebase500msFlicker++;
//	TimerImpedaceTestOutTime++;
//	gu8_Time_SleepMode_GetZero_Out_Time++;
//	gbv_8ms_Using_Key_Scan =1;
}
//@----------Timebase1 中斷入口函數-----------@
DEFINE_ISR(Timebase1_ISR, Timebase1_VECTOR)
{

	gu8v_HaltTime++;
	

}

//@-----------UART0 中斷入口函數--------------@
//DEFINE_ISR(UART0_ISR, UART0_VECTOR)
//{
//
//}
//@-----------UART1 中斷入口函數--------------@
//DEFINE_ISR(UART1_ISR, UART1_VECTOR)
//{
//
//}
//@-------------SPI 中斷入口函數--------------@
DEFINE_ISR(SPI_ISR, SPI_VECTOR)
{

}
//@------------SIM 中斷入口函數---------------@
DEFINE_ISR(SIM_ISR, SIM_VECTOR)
{


}
//@-------MuFunction1 中斷入口函數-----------@
// Multi function1 PTM1 & PTM2

extern u16 RespTimerCnt;
extern u16 TimeOnTrace;


DEFINE_ISR(MuFunction1_ISR, MuFunction1_VECTOR)
{
	_ptm2af = 0;
	RespTimerCnt++;
	TimeOnTrace++;
//	gu8v_UartTxTimeOutCnt++;

}
//@-------MuFunction2 中斷入口函數-----------@
// Multi function2 LVD & EEPROM W
DEFINE_ISR(MuFunction2_ISP, MuFunction2_VECTOR)
{

}
