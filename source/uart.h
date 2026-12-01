#ifndef _UART_H_
#define _UART_H_

#define UART_TXLEN_MAX 20
#define UART_RXLEN_MAX 20


#define  TX_BUF_SIZE  20
#define  RX_BUF_SIZE  20


#define WholeBody1_Data 1
#define RightArm_Data 2
#define RightLeg_Data 3
#define Trunk_Data 4
#define LeftArm_Data 5 
#define LeftLeg_Data 6
#define WholeBody2_Data 7 
#define TwoLlegs_Data 8 
#define TwoArms_Data 9
#define RArmLLeg_Data 10
#define LArmRLeg_Data 11 


#define UART_RX_HEADER 0xF1




#define  Cali_CAL0  1
#define  Cali_CAL1  2
#define  Cali_CAL2  3
#define  Cali_CAL3  4



#define  Flag_8ms 1
#define  Flag_200ms   25
#define  Flag_1000ms  125







#define SET_UART_PIN()              { _pds0 = 0b10100000; _ifs1 = 0b00001010;} //PD3->TX,PD2->RX
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 預定義@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
#define SET_UART_ISR_DISABLE()      { _ure = 0;}
#define SET_UART_ISR_ENABLE()       { _ure = 1; _urf = 0;}

#define SET_UART_ENABLE()	        { _uarten = 1;_txen = 1;_txif = 0;_rxen= 1; _emi = 1;}
#define SET_UART_DISABLE()	        { _uarten = 0;_txen = 0;_rxen= 0 ;}

#define SET_UART_Format_D8_P0_S1()			    { _ucr1 = 0x00; }// 傳輸8bit = (8bit-Data  None-Parity  None-Add)1bit-Stop
#define SET_UART_Format_D7_PEVEN_S1()		    { _ucr1 = 0x20; }// 傳輸8bit = (7bit-Data  Enen-Parity  None-Add)1bit-Stop
#define SET_UART_Format_D7_PODD_S1()		    { _ucr1 = 0x30; }// 傳輸8bit = (7bit-Data  Odd -Parity  None-Add)1bit-Stop
#define SET_UART_Format_D9_P0_S1()			    { _ucr1 = 0x40; }// 傳輸9bit = (9bit-Data  None-Parity  None-Add)1bit-Stop
#define SET_UART_Format_D8_PEVEN_S1()		    { _ucr1 = 0x60; }// 傳輸9bit = (8bit-Data  Even-Parity  None-Add)1bit-Stop
#define SET_UART_Format_D8_PODD_S1()		    { _ucr1 = 0x70; }// 傳輸9bit = (8bit-Data  Odd-Parity   None-Add)1bit-Stop

#define SET_UART_Format_D8_P0_S2()			    { _ucr1 = 0x00; }// 傳輸8bit = (8bit-Data  None-Parity  None-Add)2bit-Stop
#define SET_UART_Format_D7_PEVEN_S2()		    { _ucr1 = 0x20; }// 傳輸8bit = (7bit-Data  Enen-Parity  None-Add)2bit-Stop
#define SET_UART_Format_D7_PODD_S2()		    { _ucr1 = 0x30; }// 傳輸8bit = (7bit-Data  Odd -Parity  None-Add)2bit-Stop
#define SET_UART_Format_D9_P0_S2()			    { _ucr1 = 0x40; }// 傳輸9bit = (9bit-Data  None-Parity  None-Add)2bit-Stop
#define SET_UART_Format_D8_PEVEN_S2()		    { _ucr1 = 0x60; }// 傳輸9bit = (8bit-Data  Even-Parity  None-Add)2bit-Stop
#define SET_UART_Format_D8_PODD_S2()		    { _ucr1 = 0x70; }// 傳輸9bit = (8bit-Data  Odd-Parity   None-Add)2bit-Stop

#define SET_UART_WAKEUP_ENABLE()			    { _wake  = 1;}
#define SET_UART_WAKEUP_DISABLE()				{ _wake  = 0;}
#define SET_UART_ADDRESS_ENABLE()				{ _adden = 1;}
#define SET_UART_ADDRESS_DISABLE()				{ _adden = 0;}
#define SET_UART_RECEIVER_IE_ENABLE()			{ _rie   = 1;} // OERR(溢出)/RXIF(有有效數據)置位時可置中斷標誌位
#define SET_UART_RECEIVER_IE_DISABLE()			{ _rie   = 0;}
#define SET_UART_TRANSMITTER_IE_ENABLE()		{ _tiie = 1;} // TIDLE(無數據傳輸)置位，可置中斷標誌位
#define SET_UART_TRANSMITTER_IE_DISABLE()		{ _tiie = 0;}
#define SET_UART_TRANSMITTER_EMPTY_ENABLE()		{ _teie = 1;} // TXIF(數據已加載到移位暫存器，TXR為空)置位時，可置中斷標誌位
#define SET_UART_TRANSMITTER_EMPTY_DISABLE()	{ _teie = 0;}



//#define _HIRC_12M_

#ifdef _HIRC_4M_
    #define SET_UART_BAUDRATE_300()			    { _brgh = 0; _brg = 207;}
    #define SET_UART_BAUDRATE_1200()			{ _brgh = 1; _brg = 207;}
    #define SET_UART_BAUDRATE_2400()			{ _brgh = 1; _brg = 103;}
    #define SET_UART_BAUDRATE_4800()			{ _brgh = 1; _brg =  51;}
    #define SET_UART_BAUDRATE_9600()			{ _brgh = 1; _brg =  25;}
    #define SET_UART_BAUDRATE_19200()		    { _brgh = 1; _brg =  12;}
    #define SET_UART_BAUDRATE_250000()		    { _brgh = 1; _brg =   0;}
#endif
#ifdef _HIRC_8M_
    #define SET_UART_BAUDRATE_1200()			{ _brgh = 0; _brg = 103;}
    #define SET_UART_BAUDRATE_2400()			{ _brgh = 1; _brg = 207;}
    #define SET_UART_BAUDRATE_4800()			{ _brgh = 1; _brg = 103;}
    #define SET_UART_BAUDRATE_9600()			{ _brgh = 1; _brg =  51;}
    #define SET_UART_BAUDRATE_19200()		    { _brgh = 1; _brg =  25;}
    #define SET_UART_BAUDRATE_38400()		    { _brgh = 1; _brg =  12;}
    #define SET_UART_BAUDRATE_250000()		    { _brgh = 1; _brg =   1;}
#endif
#ifdef _HIRC_12M_
    #define SET_UART_BAUDRATE_1200()			{ _brgh = 0; _brg = 155;}
    #define SET_UART_BAUDRATE_2400()			{ _brgh = 0; _brg =  77;}
    #define SET_UART_BAUDRATE_4800()			{ _brgh = 1; _brg = 155;}
    #define SET_UART_BAUDRATE_9600()			{ _brgh = 1; _brg =  77;}
    #define SET_UART_BAUDRATE_19200()		    { _brgh = 1; _brg =  38;}
    #define SET_UART_BAUDRATE_57600()		    { _brgh = 1; _brg =  12;}
    #define SET_UART_BAUDRATE_250000()		    { _brgh = 1; _brg =   2;}
#endif








extern void fun_uart_init(void);
extern void PowerOnUartTx();
extern void Urat_Tx_Buf(u8 *buf, u8 len);



extern unsigned char  gu8v_TBRxTimeOutCnt;
extern unsigned char  gu8v_TBTxCycle;
extern unsigned char  lu8v_RxBufoffset;
extern u8 gbv_UartTxBusy;
extern u8 gbv_UartRxSuccess;
extern u8 gbv_UartFrameRxing;

extern unsigned char  UartTxLen;

extern unsigned char  lu8v_ProtocolTxBufoffset;
extern unsigned char  lu8v_ProtocolRxBufoffset;


extern u8 CalibrationFlag ;

extern u8 Delay_8ms_flag;


extern unsigned long temp1;
extern unsigned long temp2;
extern unsigned long tempadcwh;
extern unsigned long encrypt_bodyohm;
extern volatile u8 wakeup_android;
extern volatile u8 wakedown_android;


extern volatile unsigned int  upweight;
extern volatile u8 gv8u_uart_rxnoack_count;
extern volatile u8 UartTxBusy;
extern volatile u8 UartRxNum;
extern volatile u8 UartRxTag;

extern   u8 tx_buffer[TX_BUF_SIZE];
extern   u8 rx_buffer[RX_BUF_SIZE];




#endif
