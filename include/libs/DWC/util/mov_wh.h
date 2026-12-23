#ifndef LIBS_DWC_UTIL_MOV_WH_H
#define LIBS_DWC_UTIL_MOV_WH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_standard.h"

typedef struct DWCi_MOV_WHState DWCi_MOV_WHState;
typedef struct DWCi_MOV_WHWork DWCi_MOV_WHWork;
typedef struct UnkArg_0208add8 UnkArg_0208add8;
typedef struct UnkArg_0208b408 UnkArg_0208b408;
typedef struct UnkMsg_0208aec8 UnkMsg_0208aec8;
typedef struct UnkMsg_0208b010 UnkMsg_0208b010;
typedef struct WMDataSet WMDataSet;
typedef struct WMDataSharingInfo WMDataSharingInfo;
typedef struct WMParentParam WMParentParam;

struct DWCi_MOV_WHWork {
    /* 000 */ WMParentParam parentParam;
    /* 040 */ s32 sysState;  /* DWCi_MOV_WHSysState */
    /* 044 */ s32 connectMode;  /* DWCi_MOV_WHConnectMode */
    /* 048 */ s32 unk_48;  /* cleared in Initialize, else unused (receiver function in the public sample) */
    /* 04c */ BOOL (*judgeAcceptFunc)(void *startParentCallback);
    /* 050 */ u16 myAid;
    /* 052 */ u16 connectBitmap;  /* bit 0 = parent */
    /* 054 */ s32 errCode;
    /* 058 */ u32 rand;  /* rand = rand * 10dcdh + 3039h */
    /* 05c */ u16 channel;  /* result of the measurement */
    /* 05e */ u16 channelBusyRatio;  /* lowest ratio so far, starts at 101 */
    /* 060 */ u16 channelBitmap;  /* channels with that ratio, bit = channel - 1 */
    /* 062 */ u8 pad_62[0x1e];
    /* 080 */ u8 wmBuffer[0xf00];  /* WM_Initialize */
    /* f80 */ u8 sendBuffer[0xe0];  /* WM_StartMP */
    /* 1060 */ u8 recvBuffer[0x240];  /* WM_StartMP */
    /* 12a0 */ s32 sendBufferSize;  /* e0h */
    /* 12a4 */ s32 recvBufferSize;  /* 180h */
    /* 12a8 */ u8 unk_12a8[0x100];  /* not used by the retained functions */
    /* 13a8 */ void *unk_13a8;  /* cleared by SetWork, else unused */
    /* 13ac */ u16 (*parentWEPKeyGenerator)(u16 *wepkey, const WMParentParam *param);  /* NULL here */
    /* 13b0 */ void *unk_13b0;  /* cleared by SetWork (child WEP key generator in the public sample) */
    /* 13b4 */ u8 pad_13b4[0xc];
    /* 13c0 */ u16 wepKey[0x10];
    /* 13e0 */ WMDataSharingInfo dsInfo;
    /* 1c00 */ WMDataSet dataSet;
    /* 1e00 */ u8 keySharingBuf[0x820];  /* WMKeySetBuf */
};

struct DWCi_MOV_WHState {
    /* 000 */ void (*print)(u32 mask, const char *fmt, ...);  /* debug output, mask 08000000h; never set in this program */
    /* 004 */ DWCi_MOV_WHWork *work;
};

struct UnkArg_0208b408 {
    u16 f0;
    u16 err;
    u8 pad4[4];
    u16 ch;
    u16 busy;
};

struct UnkArg_0208add8 {
    u16 f0;
    u16 err;
};

struct UnkMsg_0208aec8 {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u8 pada[0x10 - 0xa];
    u16 f10;
};

struct UnkMsg_0208b010 {
    u16 f0;
    u16 f2;
    u16 f4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sStateNames_mov_wh[];
extern u8 data_0210e770[];
extern u8 data_0210e778[];
extern u8 data_0210e77c[];
extern u8 data_0210e7a8[];
extern u8 data_0210e7d4[];
extern u8 data_0210e7f4[];
extern u8 data_0210e824[];
extern u8 data_0210e84c[];
extern u8 data_0210e864[];
extern char data_0210e87c[];
extern u8 data_0210e894[];
extern u8 data_0210e8ac[];
extern u8 data_0210e8c8[];
extern u8 data_0210e8f8[];
extern char data_0210e92c[];
extern char data_0210e950[];
extern u8 sState_mov_wh[];

void DWCi_MOV_WH_SetWork(u8 *p0);
void DWCi_MOV_WH_ChangeSysState(s32 p0);
void DWCi_MOV_WH_SetError(s32 p0);
s32 DWCi_MOV_WH_StateInSetParentParam(void);
void DWCi_MOV_WH_StateOutSetParentParam(UnkArg_0208add8 *arg);
BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void);
void DWCi_MOV_WH_StateOutSetParentWEPKey(u8 *p0);
s32 DWCi_MOV_WH_StateInStartParent(void);
void DWCi_MOV_WH_StateOutStartParent(UnkMsg_0208aec8 *msg);
BOOL DWCi_MOV_WH_StateInStartParentMP(void);
void DWCi_MOV_WH_StateOutStartParentMP(UnkMsg_0208b010 *msg);
s32 DWCi_MOV_WH_StateInStartParentKeyShare(void);
s32 DWCi_MOV_WH_StateInEndParentKeyShare(void);
s32 DWCi_MOV_WH_StateInEndParentMP(void);
void DWCi_MOV_WH_StateOutEndParentMP(u8 *p0);
s32 DWCi_MOV_WH_StateInEndParent(void);
void DWCi_MOV_WH_StateOutEndParent(u8 *p0);
s32 DWCi_MOV_WH_StateInEndChildKeyShare(void);
s32 DWCi_MOV_WH_StateInEndChildMP(void);
void DWCi_MOV_WH_StateOutEndChildMP(u8 *p0);
s32 DWCi_MOV_WH_StateInEndChild(void);
void DWCi_MOV_WH_StateOutEndChild(u8 *p0);
s32 DWCi_MOV_WH_StateInReset(void);
void DWCi_MOV_WH_StateOutReset(u8 *p0);
void DWCi_MOV_WH_StateOutEnd(u8 *p0);
void DWCi_MOV_WH_SetGgid(s32 p0);
s32 DWCi_MOV_WH_GetBitmap(void);
s32 DWCi_MOV_WH_GetSystemState(void);
BOOL DWCi_MOV_WH_StartMeasureChannel(void);
u16 DWCi_MOV_WH_StateInMeasureChannel(u16 ch);
void DWCi_MOV_WH_StateOutMeasureChannel(UnkArg_0208b408 *arg);
void DWCi_MOV_WH_MeasureChannel(s32 p0, s32 p1);
s32 DWCi_MOV_WH_GetMeasureChannel(void);
s16 DWCi_MOV_WH_SelectChannel(u16 bitmap);
BOOL DWCi_MOV_WH_Initialize(void);
void DWCi_MOV_WH_IndicateHandler(u8 *p0);
s32 DWCi_MOV_WH_StateInInitialize(void);
void DWCi_MOV_WH_StateOutInitialize(u8 *p0);
s32 DWCi_MOV_WH_ParentConnect(s32 mode, u16 a, u16 b);
void DWCi_MOV_WH_SetJudgeAcceptFunc(s32 p0);
void DWCi_MOV_WH_GetSharedDataAdr(s32 p0);
BOOL DWCi_MOV_WH_StepDataSharing(const void *send);
void DWCi_MOV_WH_Reset(void);
void DWCi_MOV_WH_Finalize(void);
s32 DWCi_MOV_WH_End(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_MOV_WH_H */
