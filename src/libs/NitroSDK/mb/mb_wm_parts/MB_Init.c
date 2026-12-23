#include <nitro/types.h>
#include "base.h"

typedef struct MBUserInfo MBUserInfo;
typedef struct MBWmParam MBWmParam;
typedef struct UnkCtx_021295f0 UnkCtx_021295f0;
typedef struct UnkP_020d3db8 UnkP_020d3db8;
typedef struct UnkQ_020d3db8 UnkQ_020d3db8;

struct MBUserInfo {
    /* 000 */ u8 favoriteColor : 4;  /* not read here */
    /* 000 */ u8 playerNo : 4;  /* not read here */
    /* 001 */ u8 nameLength;  /* characters in name */
    /* 002 */ u16 name[10];  /* not terminated; copied to a cleared buffer of 11 characters */
};

struct MBWmParam {
    /* 000 */ u16 mpLifeTime;  /* 28h; order from the WM_SetLifeTime call (table, cam, frame, mp) = +4, +2, +6, +0 */
    /* 002 */ u16 camLifeTime;  /* 28h */
    /* 004 */ u16 tableNumber;  /* ffff */
    /* 006 */ u16 frameLifeTime;  /* 5 */
    /* 008 */ u32 powerSave;  /* 1, argument of WM_StartParentEx */
    /* 00c */ const u16 *defaultGameName;  /* "multiboot"; MB_Init moves it on */
    /* 010 */ u32 ggidFilterValue;  /* ffffffff */
    /* 014 */ u32 ggidFilterMask;  /* ffffffff; a parent is skipped when (ggid & mask) == (value & mask) */
};

struct UnkP_020d3db8 {
    u8 pad0[8];
    u32 f8;        /* 0x008 */
    u16 fc;        /* 0x00c */
    u16 fe;        /* 0x00e */
    u16 f10;       /* 0x010 */
    u16 f12;       /* 0x012 */
    u16 f14;       /* 0x014 */
    u16 f16;       /* 0x016 */
    u16 f18;       /* 0x018 */
    u8 pad1a[0x500 - 0x1a];
    u16 f500;      /* 0x500 */
    u16 f502;      /* 0x502 */
    void *f504;    /* 0x504 */
    u8 pad508[4];
    u8 f50c;       /* 0x50c */
    u8 f50d;       /* 0x50d */
    u8 pad50e[0x518 - 0x50e];
    u16 f518;      /* 0x518 */
    u16 f51a;      /* 0x51a */
    u8 pad51c[0x52c - 0x51c];
    u16 f52c;      /* 0x52c */
    u8 pad52e[2];
    u16 f530[4];   /* 0x530 */
    u16 f538[16];  /* 0x538 */
};

struct UnkQ_020d3db8 {
    u8 pad0[0x400];
    u8 f400[0x1300 - 0x400];
    MBUserInfo cfg;  /* 0x1300 */
    u16 busy;             /* 0x1316 */
    u8 pad1318[4];
    u32 f131c;            /* 0x131c */
};

struct UnkCtx_021295f0 {
    u16 f0;
    u8 pad2[0xa];
    UnkP_020d3db8 *p;   /* 0x0c */
    UnkQ_020d3db8 *q;   /* 0x10 */
};

extern UnkCtx_021295f0 sWork_mb_wm;
/* Seen as constant data here: the string pointer store is then independent of
 * the copy through the u16 pointer (order in the second loop). */
extern const u8 sWmParam_mb_wm[];
#define DEF_020d3db8 ((MBWmParam *)sWmParam_mb_wm)

u32 WM_GetNextTgid(void);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void MIi_CpuClear32(u32 val, void *dst, u32 len);
void MIi_CpuClear16(u32 val, void *dst, u32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 len);
u16 MBi_GetBeaconPeriodDispersion(void);

#pragma thumb on
/* ptr serves both copy loops and stays one variable (one register). */
#pragma opt_lifetimes off
int MB_Init(void *work, MBUserInfo *cfg, u32 a2, u32 a3, u32 a4) {
    int i;
    u16 c;
    u16 *d;
    UnkQ_020d3db8 *q;
    UnkP_020d3db8 *p;
    u16 *ptr;
    u32 en;
    int j;

    if (sWork_mb_wm.q != NULL && sWork_mb_wm.q->busy != 0) {
        return 2;
    }
    p = (UnkP_020d3db8 *)(((u32)work + 0x1f) & ~0x1f);
    q = (UnkQ_020d3db8 *)(((u32)p + 0x1e1f) & ~0x1f);
    if (a3 == 0x10000) {
        a3 = WM_GetNextTgid();
    }
    en = OS_DisableInterrupts();
    DEF_020d3db8->tableNumber = 0xffff;
    DEF_020d3db8->frameLifeTime = 5;
    DEF_020d3db8->camLifeTime = 0x28;
    DEF_020d3db8->mpLifeTime = 0x28;
    DEF_020d3db8->powerSave = 1;
    sWork_mb_wm.f0 = (u16)a4;
    sWork_mb_wm.p = p;
    sWork_mb_wm.q = q;
    MIi_CpuClear32(0, p, 0x1e00);
    MIi_CpuClear16(0, q, 0x1340);
    ptr = p->f530;
    for (i = 0; i < cfg->nameLength; i++) {
        *ptr++ = cfg->name[i];
    }
    d = p->f538;
    ptr = (u16 *)DEF_020d3db8->defaultGameName;
    for (j = 0; j < 16; j++) {
        c = *ptr;
        if (c == 0) {
            break;
        }
        ptr++;
        *d = c;
        d++;
        DEF_020d3db8->defaultGameName = ptr;
    }
    MI_CpuCopy8(cfg, &q->cfg, sizeof(MBUserInfo));
    if (cfg->nameLength < 10) {
        q->cfg.name[cfg->nameLength] = 0;
    }
    p->f500 = 0x100;
    p->f502 = 8;
    p->f518 = 0;
    p->f51a = 0;
    p->f52c = 1;
    p->f504 = q->f400;
    p->fe = 0;
    p->f12 = 0;
    p->f16 = 1;
    p->f14 = 0;
    p->f8 = a2;
    p->fc = (u16)a3;
    p->f18 = MBi_GetBeaconPeriodDispersion() + 0xc8;
    p->f10 = 0xf;
    p->f50c = 0;
    p->f50d = 0;
    q->busy = 1;
    q->f131c = 0;
    OS_RestoreInterrupts(en);
    return 0;
}

#pragma opt_lifetimes reset
#pragma thumb reset
