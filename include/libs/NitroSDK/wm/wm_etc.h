#ifndef LIBS_NITROSDK_WM_WM_ETC_H
#define LIBS_NITROSDK_WM_WM_ETC_H

#include <nitro/types.h>
#include "base.h"

typedef struct WMMeasureChannelReq WMMeasureChannelReq;

struct WMMeasureChannelReq {
    /* 000 */ u16 apiid;
    /* 002 */ u16 ccaMode;
    /* 004 */ u16 edThreshold;
    /* 006 */ u16 channel;
    /* 008 */ u16 measureTime;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sGameInfo_wm_etc[];

s32 WM_SetWEPKey(s32 p0, s32 p1, s32 p2);
s32 WM_SetWEPKeyEx(s32 p0, s32 p1, s32 p2, s32 p3);
s32 WM_SetGameInfo(void *cb, const void *src, u32 len, u32 a, u16 b, u8 c);
s32 WM_SetBeaconIndication(s32 p0, s32 p1);
s32 WM_SetLifeTime(void *cb, u32 a, u32 b, u32 c, u16 d);
s32 WM_MeasureChannel(void *cb, u16 a, u16 b, u16 c, u16 d);
s32 WM_SetEntry(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_ETC_H */
