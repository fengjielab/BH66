#ifndef _COMMUNICATE_H_
#define _COMMUNICATE_H_



extern unsigned char footCheckAttempt;
void FootCheck_Poll(void);

#define TraceTime  500

#define WakeWeight  100


#define  Major_Version  (0x01)	// ÷˜∞Ê±æ∫≈
#define  Minor_Version  (0x01)	// –ﬁ∂©∞Ê±æ??
#define  Build_Version  (0x01)	// ±‡“Î∞Ê±æ??


typedef struct {
	u8 Major_Version_Number; 	// ÷˜∞Ê±æ∫≈
	u8 Minor_Version_Number;	// –ﬁ∂©∞Ê±æ??	
	u8 Build_Number; 		    // ±‡“Î∞Ê±æ??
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

//‘›¥Ê«¯”Ú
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


//extern COMM_BUF_T CommBufCb;
//
//extern COM_DATA_T ComData;



extern volatile  u8 EventResp;
extern VERSION Vertab;

//*********************************************//
extern volatile u8 get_two_arms;
extern volatile u8 get_two_arms_step;
extern u8 two_arms[6];

extern volatile u8 get_left_leg;
extern volatile u8 get_left_leg_step;
extern u8 left_leg[6];

extern volatile u8 get_right_leg;
extern volatile u8 get_right_leg_step;
extern u8 right_leg[6];

extern volatile u8 get_left_arm;
extern volatile u8 get_left_arm_step;
extern u8 left_arm[6];

extern volatile u8 get_right_arm;
extern volatile u8 get_right_arm_step;
extern u8 right_arm[6];

//*********************************************//

extern volatile u8 get_left_body;
extern volatile u8 get_left_body_step;
extern u8 left_body[6];

extern volatile u8 get_right_body;
extern volatile u8 get_right_body_step;
extern u8 right_body[6];

extern volatile u8 get_left_arm_right_leg;
extern volatile u8 get_left_arm_right_leg_step;
extern u8 left_arm_right_leg[6];

extern volatile u8 get_right_arm_left_leg;
extern volatile u8 get_right_arm_left_leg_step;
extern u8 right_arm_left_leg[6];

extern volatile u8 get_two_legs;
extern volatile u8 get_two_legs_step;
extern u8 two_legs[6];

extern volatile u8 get_trunk;
extern volatile u8 get_trunk_step;
extern u8 trunk[6];
//*********************************************//

extern volatile u8 get_version;
extern void Comm_Init(void);
extern void CommSendFrame(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData, u8*data, u8 len);
extern void Trace_Proc();
extern void CommChan_Proc(void);

extern void print_cali (u8 state, u8 time);
extern void UploadWhight();
extern void CalibrationSuccess();
extern void CalibrationFail();
extern void AndroidWake_Proc();
extern void AndroidDown_Proc();
extern void UploadImpedance();
extern void UploadStart();

extern void CalibrationReslut_ljl(u8 data);

                                      
void CommSendFrame_get_test_1(PCOMM_BUF_T pCommBuf, PCOM_DATA_T pComData,u8 cmd,u8 data_1, u8 data_2,u8 data_3, u8 data_4);
void CommSendFrame_get_test(u8 cmd,u8 data_1, u8 data_2,u8 data_3, u8 data_4, u8 data_5, u8 data_6);
void CommSendFrame_get_weight_test();

void Impedance_get_two_arms();
void Impedance_get_left_leg();
void Impedance_get_right_leg();
void Impedance_get_left_arm();
void Impedance_get_right_arm();  
void Impedance_get_left_body();
void Impedance_get_right_body();
void Impedance_get_left_arm_right_leg();
void Impedance_get_right_arm_left_leg();
void Impedance_get_two_legs();   
void Impedance_get_trunk();
/*void Print_step(u8 step);*/
                               
#endif
