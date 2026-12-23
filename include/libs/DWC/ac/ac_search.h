#ifndef LIBS_DWC_AC_AC_SEARCH_H
#define LIBS_DWC_AC_AC_SEARCH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_callback.h"

typedef struct DWCiAcSearch DWCiAcSearch;
typedef struct FoundAp FoundAp;
typedef struct SearchEntry SearchEntry;
typedef struct W60Bits_02070718 W60Bits_02070718;
typedef struct W60Blk10 W60Blk10;
typedef struct W60Blk10_02070718 W60Blk10_02070718;
typedef struct W60Ent2 W60Ent2;

/* Alternate view used by the send/retry functions. */
struct W60Ent2 {
    u8 pad0[4];
    u8 f4[8];      /* 0x04 */
    u8 fc[0x2a];   /* 0x0c */
    u16 f36;       /* 0x36 */
    u8 pad38[0xc0 - 0x38];
};

struct W60Blk10 {
    u8 pad0[0x300];
    SearchEntry slot[9];         /* 0x300 */
    FoundAp flags[11];       /* 0x444 */
    W60Ent2 ent[11];         /* 0x470 */
    u64 tick;                /* 0xcb0 */
    u8 padcb8[0xd0f - 0xcb8];
    u8 idx;                  /* 0xd0f */
    u8 cnt;                  /* 0xd10 */
    s8 sel;                  /* 0xd11 */
    u8 n;                    /* 0xd12 */
    u8 padd13[2];
    u8 round;                /* 0xd15 */
    u8 padd16[0xd24 - 0xd16];
    u16 timeout;             /* 0xd24 */
};

struct W60Bits_02070718 {
    u8 mode : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};

struct W60Blk10_02070718 {
    u8 pad0[0x444];
    FoundAp rec[11];    /* 0x444 */
    u8 ent[11][0xc0];           /* 0x470 */
    u8 padcb0[0xd0c - 0xcb0];
    W60Bits_02070718 bits;      /* 0xd0c */
    u8 padd0d;
    u8 fd0e;                    /* 0xd0e */
    u8 padd0f[3];
    u8 n;                       /* 0xd12 */
    u8 cur;                     /* 0xd13 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 kChannelOptions_ac_search[];

u32 DWCi_AC_ProcessDisconnect(void);
u32 DWCi_AC_ProcessSearch(void);
void DWCi_AC_AddHiddenChannel(s32 p0);
void DWCi_AC_StartSearch(s32 mode);
u32 DWCi_AC_StartFirstSearch(u8 *o);
u32 DWCi_AC_RestartSearch(u8 *o);
u32 DWCi_AC_ProcessBroadcastSearch(u8 *o);
s32 DWCi_AC_ProcessDirectedSearch(W60Blk10 *o);
s32 DWCi_AC_ProcessHiddenSearch(DWCiAcSearch *o);
u32 DWCi_AC_GoToNextSearch(u8 *o, u32 st);
s32 DWCi_AC_SelectAp(W60Blk10_02070718 *o, s32 st);
u32 DWCi_AC_StartHiddenSearch(u8 *o);
s8 DWCi_AC_GetFirstChannel(BOOL odd);
s8 DWCi_AC_GetNextChannel(s8 i);
s8 DWCi_AC_GetHiddenChannel(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_SEARCH_H */
