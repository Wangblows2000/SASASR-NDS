// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include "base.h"

typedef struct MbBeacon_020d2e1c MbBeacon_020d2e1c;
typedef struct MbParent_020d2e1c MbParent_020d2e1c;
typedef struct MbState_020d2e1c MbState_020d2e1c;
typedef struct MbUser_020d2e1c MbUser_020d2e1c;

struct MbParent_020d2e1c {
    u8 pad0[0x10];
    s32 mode;
    void (*cb)(u32);
    u8 *list;
    u8 *cur;
};

struct MbState_020d2e1c {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 pad7[2];
    u8 seq;
};

struct MbBeacon_020d2e1c {
    u32 ggid;
    u8 kind : 2;
    u8 ver : 6;
    u8 b5;
    u8 b6;
    u8 seq;
    u16 sum;
    u8 ba;
    u8 padb;
    u16 hc;
    u16 he;
};

struct MbUser_020d2e1c {
    u8 flags;
    u8 pad[0x15];
};

#pragma thumb on

extern MbParent_020d2e1c sGameInfoList_mb_gameinfo;
extern MbState_020d2e1c sSendStatus_mb_gameinfo;
extern MbBeacon_020d2e1c sSendBeacon_mb_gameinfo;
extern u16 data_02129588[];
extern MbUser_020d2e1c data_02129590[];
extern u8 data_021295e8[];

void MBi_ReadyVolatBeacon(void);
void MIi_CpuClear16(u32 v, void *dst, u32 n);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
u16 MBi_calc_cksum(const u16 *p, s32 len);
void WM_SetGameInfo(u32 a, void *buf, u32 size, u32 b, u32 c, u8 d);

static inline u32 Or_020d2e1c(u32 a, u32 b) { return a | b; }

void MBi_SendVolatBeacon(u32 a0, u16 a1, u8 a2) {
    u8 *pw;
    s32 i;
    u32 n;
    MbParent_020d2e1c *pp;
    u16 mask;

    if (sSendStatus_mb_gameinfo.f6 != sGameInfoList_mb_gameinfo.cur[0x4b4]) {
        MBi_ReadyVolatBeacon();
    }
    pw = sGameInfoList_mb_gameinfo.cur;
    sSendBeacon_mb_gameinfo.kind = 2;
    sSendBeacon_mb_gameinfo.b5 = pw[0x4b3];
    sSendBeacon_mb_gameinfo.b6 = sSendStatus_mb_gameinfo.f6;
    sSendBeacon_mb_gameinfo.ggid = *(u32 *)(pw + 0x4b8);
    sSendBeacon_mb_gameinfo.ver = pw[0x4b5];
    sSendBeacon_mb_gameinfo.seq = sSendStatus_mb_gameinfo.seq++;
    sSendBeacon_mb_gameinfo.ba = pw[0x358];
    sSendBeacon_mb_gameinfo.hc = *(u16 *)(pw + 0x35a);
    sSendBeacon_mb_gameinfo.he = *(u16 *)(pw + 0x35c);
    if (sGameInfoList_mb_gameinfo.mode == 0 && sGameInfoList_mb_gameinfo.cb != NULL) {
        sGameInfoList_mb_gameinfo.cb(*(u32 *)(pw + 0x4b8));
    }
    pp = &sGameInfoList_mb_gameinfo;
    for (i = 0; i < 8; i++) {
        data_021295e8[i] = pp->cur[0x4a8 + i];
    }
    MIi_CpuClear16(0, data_02129590, 0x58);
    n = 0;
    mask = (u16)(*(u16 *)(pp->cur + 0x4b0) ^ *(u16 *)(pp->cur + 0x35a));
    for (i = 0; i < 15; i++) {
        if (mask & (2U << i)) {
            MIi_CpuCopy16(pp->cur + 0x35e + i * 0x16, &data_02129590[n], 0x16);
            *(u16 *)(pp->cur + 0x4b0) |= (u16)(2 << i);
            n++;
            if (n == 4) {
                break;
            }
        }
    }
    if (n < 4) {
        data_02129590[n].flags &= ~0xf0;
    }
    sSendBeacon_mb_gameinfo.sum = 0;
    sSendBeacon_mb_gameinfo.sum = MBi_calc_cksum(data_02129588, 0x68);
    if (*(u16 *)(sGameInfoList_mb_gameinfo.cur + 0x4b0) == *(u16 *)(sGameInfoList_mb_gameinfo.cur + 0x35a)) {
        sSendStatus_mb_gameinfo.f4 = 1;
    }
    WM_SetGameInfo(0, &sSendBeacon_mb_gameinfo, 0x70, a0, a1, (u8)Or_020d2e1c(1, 2 | a2));
    if (sGameInfoList_mb_gameinfo.mode == 1 && sGameInfoList_mb_gameinfo.cb != NULL) {
        sGameInfoList_mb_gameinfo.cb(*(u32 *)(sGameInfoList_mb_gameinfo.cur + 0x4b8));
    }
}

#pragma thumb reset
