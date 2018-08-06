//====================================================================//
//串口逻辑目前为中断中收发，需要包装消息队列与内存分配。暂改为以下
//180514,更改为等待中断。延迟可接受。
//发送字节buf,不能套嵌。
//自增动作要在TXIF里面实现
//需要加入fifo，用来控制数据流,180704
//===================================================================//

//#include "mcu.h"
//#include "var.h"
//#include "var_ext.h"
#include "typedef.h"
#include "BH66F26X0_SYS.h"

#include "uart.h"
#include "BH66F2650.h"

#include "..\BH66F26x0_BodyFat_SDK\SDK_Interface.h"
//#include "led.h"
#include "BodyFat_R.h"
#include "communicate.h"


unsigned char  gu8v_TBRxTimeOutCnt;
unsigned char  gu8v_TBTxCycle;
unsigned char  lu8v_RxBufoffset;
u8 gbv_UartTxBusy;
u8 gbv_UartRxSuccess;
u8 gbv_UartFrameRxing;

unsigned char  UartTxLen;

unsigned char  lu8v_ProtocolTxBufoffset;
unsigned char  lu8v_ProtocolRxBufoffset;


u8 CalibrationFlag ;

u8 Delay_8ms_flag;


unsigned long temp1;
unsigned long temp2;
unsigned long tempadcwh;
unsigned long encrypt_bodyohm;

volatile u8 wakeup_android;
volatile u8 wakedown_android;


volatile unsigned int  upweight;
volatile u8 gv8u_uart_rxnoack_count;
volatile u8 UartTxBusy;
volatile u8 UartRxNum;
static volatile u8 tx_buffer[TX_BUF_SIZE];
static volatile u8 rx_buffer[RX_BUF_SIZE];






void Urat_Tx_Buf(u8 *buf, u8 len)
{
	u8 i;
	i = 0;
	//MemCpyU8(tx_buffer, buf, len);	
	while(i < len)
	{
		UartTxBusy = 1;
		GCC_NOP();
		if(_txif == 1)
		{
			_txr_rxr = *buf++;
			i++;							
		}	
	}
	UartTxBusy = 0;
}		



DEFINE_ISR(ISR_uart, UART_VECTOR)		//UART 中断接收
{
	if (_nf | _ferr | _oerr)	//  噪声干扰错误 | 帧错误 | 溢出错误
	{
		_acc = _usr;
		_acc = _txr_rxr;
	}

	else
	{
		if (_rxif && UartTxBusy == 0)
		{		
			gv8u_uart_rxnoack_count = 0;
			if(UartRxNum < UART_RXLEN_MAX)	
			{		
				rx_buffer[UartRxNum] = _txr_rxr;	
				UartRxNum++;
				if(_rxif == 1)
				{	
					if(UartRxNum < UART_RXLEN_MAX)	
					{	
						rx_buffer[UartRxNum] = _txr_rxr;
						UartRxNum++;					
						//GCC_NOP();
					}
					else
					{
						_acc = _txr_rxr;
					}
				}
				
			}
			else
			{
				_acc = _txr_rxr;
			}
		
		}

	}
	
	_urf = 0;
}



/*
void PowerOnUartTx()
{
	 
	u8 i =0;
	u8 buf[3];
	buf[0] = 0xaa;
	buf[1] = 0xbb;
	buf[2] = 0xcc;

	while(i<3)
    {
		if(_tidle == 1)	
		{
			
			GCC_NOP();
			if(_txif == 1)
			{
				_txr_rxr = buf[i];
				i++;				
			}
		}
			
    }

}

*/


void  fun_uart_init()
{
	SET_UART_PIN();		// IO 設置為UART
	// 數據傳輸格式設定
	SET_UART_Format_D8_P0_S1();
	// 波特率設定
	SET_UART_BAUDRATE_9600();
	SET_UART_ADDRESS_DISABLE();
	SET_UART_WAKEUP_ENABLE();
	SET_UART_RECEIVER_IE_ENABLE();
	SET_UART_TRANSMITTER_IE_ENABLE();
	SET_UART_TRANSMITTER_EMPTY_ENABLE();
	SET_UART_ENABLE();
	SET_UART_ISR_ENABLE();
	
}

#if 0
//发送也放入中断中处理
DEFINE_ISR(ISR_uart, UART_VECTOR)
{
	// 奇偶校验出错
	// if (_perr0)
	// {
	// 	_acc = _usr;
	// 	_acc = _txr_rxr;
	// }
	// 錯誤處理
	if (_nf | _ferr | _oerr)	//  噪声干扰错误 | 帧错误 | 溢出错误
	{
		_acc = _usr;
		_acc = _txr_rxr;
		lu8v_ProtocolRxBufoffset = 0;
	}
	// 发送数据
	if (_txif && gbv_UartTxBusy)
	{
		if ( lu8v_ProtocolTxBufoffset < UartTxLen)
		{
			_txr_rxr = gv8u_ext_uart_txdata[lu8v_ProtocolTxBufoffset];
			lu8v_ProtocolTxBufoffset++;
		}
		else
		{
			if (_tidle)
			{
				lu8v_ProtocolTxBufoffset = 0;
				gbv_UartTxBusy = 0;
				//_uarten = 1;
			}
		}
	}
	// 接收数据
	if (_rxif && gbv_UartRxSuccess == 0 && gbv_UartTxBusy == 0)
	{
		//_txen = 0;
		gv8u_ext_uart_rxdata[lu8v_ProtocolRxBufoffset] = _txr_rxr;
		lu8v_ProtocolRxBufoffset++;

		if (lu8v_ProtocolRxBufoffset >= UART_RXLEN_MAX)
		{
			lu8v_ProtocolRxBufoffset = 0;
			gbv_UartRxSuccess = 1;		
			//_txen = 1;
		}
	

		if (gv8u_ext_uart_rxdata[0] == UART_RX_HEADER)
		{
			if (lu8v_ProtocolRxBufoffset >= gv8u_ext_uart_rxdata[1] + 1)
			{
				lu8v_ProtocolRxBufoffset = 0;	
				gbv_UartRxSuccess = 1;		
				//_txen = 1;
			}
			
		}
	}
}




#endif




