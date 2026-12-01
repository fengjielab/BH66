#ifndef _CMDMSG_H_
#define _CMDMSG_H_


#define FRAMEHEAD		0xF0	
#define FRAMETAIL		0xF1	


// port define
#define DEVICE_ALL              0X00 //广播所有端口
#define DEVICE_ANDROID_BOARD    0X01 // Android
#define DEVICE_TRANSFER_BOARD   0X02 // 主控转接
#define DEVICE_HT_WEIGHT        0X11 // 称重
#define DEVICE_HT_BODY_FAT      0X21 // 阻抗
#define DEVICE_HT_HEIGHT        0X31 // 高度
#define DEVICE_LED1             0X41 //
#define DEVICE_LED2             0X42 //
#define DEVICE_LED3             0X43 //
#define DEVICE_LED4             0X44 //

//response define地址二
#define DISINTERACTIVE_MODE  	    0X00 // 不应答模式
#define INTERACTIVE_MODE	        0X01 // 应答


//event define
//************************************//
//#define EVENT_GET_STATA      0X10	//（获取状态）
//#define EVENT_GET_DATA       0X11	//（获取数据）
//#define EVENT_SEND_STATA     0X20	//（上报状态）
//#define EVENT_SEND_DATA      0X21	//（上报数据）
//#define EVENT_RESPONSE       0X30	//（响应）
//#define EVENT_SET_BRIGHTNESS 0X40	//（设置亮度）
//#define EVENT_SET_FREQUENCY  0X41	//（设置频率）
//#define EVENT_BH66  		   0X50	//	体重阻抗板子使用同样的芯片和软件

//************************************//


//GET define
#define EVENT_GET_VERSION	0X10	//获取版本号
#define EVENT_GET_WEIGHT	0X11	//获取体重数据
#define EVENT_GET_BFP		0X12	//获取体脂数据
#define EVENT_GET_HEIGHT	0X13	//获取身高数据

//SEND define
#define EVENT_SEND_VERSION	0X20	//上报版本号
#define EVENT_SEND_WEIGHT	0X21	//上报体重数据
#define EVENT_SEND_BFP		0X22	//上报体脂数据
#define EVENT_SEND_HEIGHT	0X23	//上报身高数据


#define EVENT_RESPONSE       0X30	//响应类型
#define EVENT_SET_BRIGHTNESS 0X40	//（设置亮度）
#define EVENT_SET_FREQUENCY  0X41	//（设置频率）


//BH66F26X0 define
//指令事件
#define	EVENT_RST_BH66     	    	0x50  //软件复位BH66芯片
#define	EVENT_CALIBRAT_WEIGHT		0x51  //体重校准指令
#define	EVENT_SET_ZERO      		0x52  //体重板取零点，去皮重量
#define	EVENT_TRACE_WEIGHT       	0x53  //查看体重具体值，100ms打印一次。
#define	EVENT_TRACE_WTADC    		0x54  //调试用，查看体重ADC值， 100ms打印一次。
#define	EVENT_GET_WTADC       		0x55  //调试用，查看一次体重ADC的值

//响应指令事件
//上下称心跳为主动发送，为强制应答模式。
//BF66芯片不会主动进行心跳检测，主控板需定时对所有IP进行心跳检测。
//主控板有权利对所有IP进行硬件复位
#define	EVENT_SEND_WTADC       		0x56  //调试用，上报ADC数据指令
#define	EVENT_WAKEUP_WT      		0x57  //上称事件
#define	EVENT_SLEEP_WT      		0x58  //下称事件
#define	EVENT_BEATHEART      		0x59  //心跳事件
#define	EVENT_START_BH66   		   	0x5A  //开机事件

//加密阻抗只提供4电极双腿阻抗，合泰服务器传参只支持双腿的算法
//******data format*******
//原始阻抗为2byte，加密阻抗为4byte,都以小端形式发送
//	addr1         addr2    addr3       addr4 	   addr5-8
//	是否加密IP   双臂ID   原始阻抗L    原始阻抗H   加密阻抗
//
//*****不加密数据格式*******目前无此方案。
//	addr1         addr2    addr3       addr4 	   addr2    addr3       addr4 
//	是否加密IP   测量ID   原始阻抗L    原始阻抗H   测量ID   原始阻抗L    原始阻抗H   


#define	HT_ENCRY_BH66   		   	0x10  //加密阻抗
#define	HT_NOENCRY_BH66   		   	0x11  //非加密阻抗

#define	HT_TOW_ARMS  		   	0x20  //双臂ID
#define	HT_LEFTARM  		   	0x21  
#define	HT_RIGHTARM 		   	0x22  
#define	HT_LEFTLEG  		   	0x23  
#define	HT_RIGHTLEG  		   	0x24  
#define	HT_TRUNK  		   		0x25  


//******** 增加具体响应类型，要不然无法判断响应的具体事件***//
//******** 如果不回复响应，传感器外设会每隔200ms发送相同数据，连发5次***//
//所有的回复响应事件为不响应模式

#define EVENT_RESPONSE_HEART       0X31  //对于心跳事件的响应
#define EVENT_RESPONSE_WAKE        0X32  //对于上称事件的响应
#define EVENT_RESPONSE_SLEEP       0X33  //对于下称事件的响应
#define EVENT_RESPONSE_UPWT    	   0X34  //对于上传体重值的响应。V1.0.1上传体重不需要响应
#define EVENT_RESPONSE_UPBIA       0X35  //对于上传阻抗值的响应。V1.0.1上传阻抗需要响应
#define EVENT_RESPONSE_GETWT       0X36  //对于获取体重值的响应。
#define EVENT_RESPONSE_GETBIA      0X37  //对于获取阻抗值的响应。




#endif
