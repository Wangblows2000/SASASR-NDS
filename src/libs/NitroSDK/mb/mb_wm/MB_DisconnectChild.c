#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSub_020d4270 {
    u8 pad0[0x5c4];
    u16 f5c4;    /* 0x5c4 */
    u16 f5c6;    /* 0x5c6 */
    u16 f5c8;    /* 0x5c8 */
    u8 pad5ca[0x5d4 - 0x5ca];
} UnkSub_020d4270;

typedef struct UnkEnt_020d4270 {
    u8 data[0x16];
} UnkEnt_020d4270;

typedef struct UnkW_020d4270 {
    u8 pad0[0x1340];
    UnkEnt_020d4270 ent[15];  /* 0x1340 */
    u16 f148a[15];            /* 0x148a */
    u32 f14a8[15];            /* 0x14a8 */
    u32 f14e4;
    u32 st[15];               /* 0x14e8 */
    u8 f1524;
    u8 f1525;
    s8 grp[15];               /* 0x1526 */
    u8 cnt;                   /* 0x1535 */
    u16 mask;                 /* 0x1536 */
    u8 pad1538[0x1754 - 0x1538];
    u16 f1754[15];            /* 0x1754 */
    u8 pad1772[0x1788 - 0x1772];
    UnkSub_020d4270 sub[16];  /* 0x1788 */
} UnkW_020d4270;

typedef struct UnkCtx_020d4270 {
    u8 pad0[0x10];
    UnkW_020d4270 *w;   /* 0x10 */
} UnkCtx_020d4270;

extern UnkCtx_020d4270 sWork_mb_wm;

void WM_Disconnect(void *f, u32 aid);
void MBi_ParentCallback(void);
void MI_CpuFill8(void *dst, u32 val, u32 len);
void MBi_ClearParentPieceBuffer(u32 aid);

void MB_DisconnectChild(u32 aid) {
    WM_Disconnect((void *)MBi_ParentCallback, aid);
    if (aid != 0 && aid < 16) {
        u32 i = aid - 1;
        sWork_mb_wm.w->f148a[i] = 0;
        MI_CpuFill8(&sWork_mb_wm.w->f14a8[i], 0, 4);
        MI_CpuFill8(&sWork_mb_wm.w->ent[i], 0, 0x16);
        MBi_ClearParentPieceBuffer(aid);
        sWork_mb_wm.w->f1754[i] = 0;
        if (sWork_mb_wm.w->grp[i] != -1) {
            u8 g = (u8)sWork_mb_wm.w->grp[i];
            s32 bit = 1 << aid;
            *(u16 *)((u8 *)sWork_mb_wm.w + g * 0x5d4 + 0x1d4e) &= (u16)~bit;
            *(u16 *)((u8 *)sWork_mb_wm.w + g * 0x5d4 + 0x1d50) |= (u16)bit;
            sWork_mb_wm.w->grp[(u32)(aid - 1)] = -1;
            *(u16 *)((u8 *)sWork_mb_wm.w + g * 0x5d4 + 0x1d4c) &= (u16)~bit;
        }
        if (sWork_mb_wm.w->mask & (1 << aid)) {
            sWork_mb_wm.w->cnt--;
            sWork_mb_wm.w->mask &= (u16)~(1 << aid);
        }
        sWork_mb_wm.w->st[i] = 0;
    }
}

#pragma thumb reset
