#ifndef _COMMUNICATE_H_
#define _COMMUNICATE_H_



#define TraceTime  50

#define WakeWeight  300


#define  Major_Version  (0x01)	// 主版本号
#define  Minor_Version  (0x00)	// 修订版本号
#define  Build_Version  (0x01)	// 编译版本号



typedef struct {
	u8 Major_Version_Number; 	// 主版本号
	u8 Minor_Version_Number;	// 修订版本号
	u8 Build_Number; 		    // 编译版本号
} VERSION,*PVERSION;


typedef struct {
    u8 *tx_buf;
    u8 *rx_buf;
    
    u8  tx_len;
    u8  rx_len;

	u8  rx_resp;
	u8	tx_resp;

    u16  tx_crc;
	u16  rx_crc;

} COMM_BUF_T, *PCOMM_BUF_T;

//暂存区域
typedef struct {
    u8 len;			//info length
    u8 s_port;		// source addr
    u8 d_port;		// dest addr
    u8 resp;		// service type
    u8 event;		// event
    u8 wt_resp_cnt;
	u8 impe_resp_cnt;
	u8 wake_resp_cnt;
	u8 sleep_resp_cnt;
	
} COM_DATA_T, *PCOM_DATA_T;

typedef struct {
    u8 resp;		// service type
    u8 event;		// event
    u8 data[2];		// data
} STR_DATA_T, *PSTR_DATA_T;


extern VERSION Vertab;

extern volatile u8 get_version;
extern void Comm_Init(void);
extern void CommSendFrame(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8*data, u8 len);
extern void Trace_Proc();
extern void CommChan_Proc(void);

extern void print_cali (u8 state, u8 time);

extern void CalibrationSuccess();
extern void CalibrationFail();
extern void AndroidWake_Proc();
extern void UploadImpedance();
extern void UploadStart();



#endif
