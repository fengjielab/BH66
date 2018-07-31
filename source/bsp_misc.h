#ifndef _BSP_MISC_H_
#define _BSP_MISC_H_


extern void MemCpyU8(u8 *dst, u8 *src, u8 num);
extern u16 Cal_CrcHL( u8 *buf, u8 len);
extern void ClearFifo(u8* buf, u8 len);
extern void MemSet_L(u8* buf, u8 v, u8 len);


#endif
