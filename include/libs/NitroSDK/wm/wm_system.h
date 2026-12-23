#ifndef LIBS_NITROSDK_WM_WM_SYSTEM_H
#define LIBS_NITROSDK_WM_WM_SYSTEM_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkInd_020de2c4 UnkInd_020de2c4;
typedef struct UnkMsg_020ddf6c UnkMsg_020ddf6c;
typedef struct WMArm9Buf WMArm9Buf;
typedef struct WMSystem WMSystem;

struct WMSystem {
    /* 000 */ vu16 isInitialized;
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ WMArm9Buf *work;
};

struct UnkMsg_020ddf6c {
    u16 f0;
    u8 pad2[0xfe];
};

struct UnkInd_020de2c4 {
    u16 apiid;   /* 0x00 */
    u16 err;     /* 0x02 */
    u16 state;   /* 0x04 */
    u16 port;    /* 0x06 */
    u32 f08;     /* 0x08 */
    u32 f0c;     /* 0x0c */
    u16 f10;     /* 0x10 */
    u16 f12;     /* 0x12 */
    u8 pad14[6];
    u16 f1a;     /* 0x1a */
    u32 arg;     /* 0x1c */
    u16 f20;     /* 0x20 */
    u16 f22;     /* 0x22 */
    u8 pad24[0x3c - 0x24];
    u16 f3c;     /* 0x3c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sSystem_wm_system[];
extern u8 sSleepCallbackInfo_wm_system[];
extern u8 sCommandQueue_wm_system[];
extern u8 sCommandMessages_wm_system[];
extern UnkInd_020de2c4 sPortCallbackArg_wm_system;
extern u8 data_0212b7bc[];
extern u8 data_0212b7cc[];
extern u16 data_0212b7e8[];
extern UnkMsg_020ddf6c sCommandBuffers_wm_system[];

s32 WM_Init(s32 p0, s32 p1);
s32 WmInitCore(void *buf, u16 dma, u32 size);
s32 WM_Finish(void);
void WMi_SetCallbackTable(s32 p0, s32 p1);
u16 *WmGetCommandBuffer4Arm7(void);
s32 WMi_SendCommand(u16 cmd, u16 n, ...);
s32 WMi_SendCommandDirect(s32 p0, s32 p1);
s32 WMi_GetSystemWork(void);
s32 WMi_CheckInitialized(void);
s32 WMi_CheckIdle(void);
s32 WMi_CheckStateEx(u32 n, ...);
void WmReceiveFifo(u32 tag, u32 data, BOOL err);
void WmClearFifoRecvFlag(void);
s32 WMi_GetStatusAddress(void);
s32 WM_GetAID(void);
s32 WM_GetConnectedAIDs(void);
void WMi_InsertSleepCallback(void);
void WMi_DeleteSleepCallback(void);
void WMi_SleepCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_SYSTEM_H */
