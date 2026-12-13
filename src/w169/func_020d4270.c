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

extern UnkCtx_020d4270 data_021295f0;

void func_020deea4(void *f, u32 aid);
void func_020d3150(void);
void func_020d5174(void *dst, u32 val, u32 len);
void func_020d4874(u32 aid);

void func_020d4270(u32 aid) {
    func_020deea4((void *)func_020d3150, aid);
    if (aid != 0 && aid < 16) {
        u32 i = aid - 1;
        data_021295f0.w->f148a[i] = 0;
        func_020d5174(&data_021295f0.w->f14a8[i], 0, 4);
        func_020d5174(&data_021295f0.w->ent[i], 0, 0x16);
        func_020d4874(aid);
        data_021295f0.w->f1754[i] = 0;
        if (data_021295f0.w->grp[i] != -1) {
            u8 g = (u8)data_021295f0.w->grp[i];
            s32 bit = 1 << aid;
            *(u16 *)((u8 *)data_021295f0.w + g * 0x5d4 + 0x1d4e) &= (u16)~bit;
            *(u16 *)((u8 *)data_021295f0.w + g * 0x5d4 + 0x1d50) |= (u16)bit;
            data_021295f0.w->grp[(u32)(aid - 1)] = -1;
            *(u16 *)((u8 *)data_021295f0.w + g * 0x5d4 + 0x1d4c) &= (u16)~bit;
        }
        if (data_021295f0.w->mask & (1 << aid)) {
            data_021295f0.w->cnt--;
            data_021295f0.w->mask &= (u16)~(1 << aid);
        }
        data_021295f0.w->st[i] = 0;
    }
}

#pragma thumb reset
