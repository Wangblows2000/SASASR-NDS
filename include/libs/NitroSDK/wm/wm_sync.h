#ifndef LIBS_NITROSDK_WM_WM_SYNC_H
#define LIBS_NITROSDK_WM_WM_SYNC_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkElem_020de980 UnkElem_020de980;
typedef struct UnkElems_020de980 UnkElems_020de980;
typedef struct UnkEnt_020de7e8 UnkEnt_020de7e8;
typedef struct UnkPkt_020de7e8 UnkPkt_020de7e8;
typedef struct UnkSrc_020de980 UnkSrc_020de980;

struct UnkElem_020de980 {
    u8 id;
    u8 len;
    u8 _2[2];
    u8 *data;
};

struct UnkElems_020de980 {
    u8 count;
    u8 _1[3];
    UnkElem_020de980 ent[16];
};

struct UnkSrc_020de980 {
    u16 len;           /* 0x00 */
    u8 _2[0x3c - 2];
    u16 flag;          /* 0x3c */
    u16 count;         /* 0x3e */
    u8 data[1];        /* 0x40 */
};

struct UnkEnt_020de7e8 {
    u8 pad0[4];
    u16 aid;    /* 0x4 */
};

struct UnkPkt_020de7e8 {
    u8 pad0[4];
    u16 count;  /* 0x4 */
    u16 stride; /* 0x6 */
    u8 pad8[2];
    u8 data[1]; /* 0xa */
};

typedef void (*UnkCb_020de654)(void *);

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sTgid_wm_sync;

s32 WM_SetIndCallback(s32 p0);
s32 WM_SetPortCallback(u16 port, UnkCb_020de654 cb, u32 arg);
s32 WM_ReadStatus(s32 p0);
s32 WM_GetMPSendBufferSize(void);
u32 WM_GetMPReceiveBufferSize(void);
UnkEnt_020de7e8 *WM_ReadMPData(UnkPkt_020de7e8 *p, u32 aid);
s32 WM_GetAllowedChannel(void);
u16 WM_GetLinkLevel(void);
u16 WM_GetDispersionBeaconPeriod(void);
u16 WM_GetDispersionScanPeriod(void);
UnkElems_020de980 WM_GetOtherElements(UnkSrc_020de980 *s);
u16 WM_GetNextTgid(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_SYNC_H */
