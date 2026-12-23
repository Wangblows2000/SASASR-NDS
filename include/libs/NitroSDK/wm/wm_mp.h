#ifndef LIBS_NITROSDK_WM_WM_MP_H
#define LIBS_NITROSDK_WM_WM_MP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wm/wm_standard.h"

typedef struct WMMPParam WMMPParam;
typedef struct WMParentParam WMParentParam;
typedef struct WMStatus WMStatus;

struct WMStatus {
    /* 000 */ u16 state;  /* WMState */
    /* 002 */ u8 unk_2[0xa];
    /* 00c */ BOOL isMpStarted;  /* mp_flag */
    /* 010 */ BOOL isDcfStarted;  /* dcf_flag */
    /* 014 */ u8 unk_14[0x28];
    /* 03c */ u16 mpMaxSendSize;
    /* 03e */ u16 mpMaxRecvSize;
    /* 040 */ u8 unk_40[0x32];
    /* 072 */ u16 mpRecvBufSize;  /* 072 bytes to invalidate behind a received buffer */
    /* 074 */ u8 unk_74[8];
    /* 07c */ u16 *mpSendBuf;  /* data == this is refused by WM_SetMPDataToPortEx */
    /* 080 */ u8 unk_80[6];
    /* 086 */ u16 unk_86;  /* invalidated only (WM_SetMPDataToPortEx) */
    /* 088 */ u8 unk_88[0x14];
    /* 09c */ u16 mpIgnoreSizePrecheck;  /* non-zero: WMi_StartMP does not check the buffer sizes */
    /* 09e */ u8 unk_9e[0x1e];
    /* 0bc */ u16 linkLevel;  /* 0..3 */
    /* 0be */ u8 unk_be[8];
    /* 0c6 */ u16 unk_c6;  /* a child may start MP only when this is 1 */
    /* 0c8 */ u8 unk_c8[0x20];
    /* 0e8 */ WMParentParam parentParam;  /* only maxEntry (0f8) is read here */
    /* 128 */ u8 unk_128[0x5a];
    /* 182 */ u16 childBitmap;  /* connected children */
    /* 184 */ u8 unk_184[4];
    /* 188 */ u16 aid;  /* 0 = parent */
};

struct WMMPParam {
    /* 000 */ u32 mask;  /* 1 min, 2 normal, 4 max frequency, 200 poll mode, 400 single packet, 800 fatal, 1000 precheck */
    /* 004 */ u16 minFrequency;
    /* 006 */ u16 frequency;
    /* 008 */ u16 maxFrequency;
    /* 00a */ u16 defaultRetryCount;
    /* 00c */ u8 minPollBmpMode;
    /* 00d */ u8 singlePacketMode;
    /* 00e */ u8 ignoreFatalErrorMode;
    /* 00f */ u8 ignoreSizePrecheckMode;
    /* 010 */ u8 unk_10[0xc];
};

#ifdef __cplusplus
extern "C" {
#endif

s32 WMi_StartMP(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, const void *tmp);
s32 WM_StartMPEx(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a, u16 b, BOOL c, BOOL d, BOOL e, BOOL f);
s32 WM_StartMP(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a);
s32 WM_SetMPParameter(void *cb, const void *param);
s32 WM_SetMPFrequency(void *cb, u16 a);
s32 WM_SetMPDataToPortEx(void *cb, void *arg, u16 *data, u16 size, u16 a, u16 b, u16 c);
s32 WM_EndMP(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_MP_H */
