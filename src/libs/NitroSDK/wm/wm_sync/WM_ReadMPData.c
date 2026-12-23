#include <nitro/types.h>

typedef struct UnkEnt_020de7e8 {
    u8 pad0[4];
    u16 aid;    /* 0x4 */
} UnkEnt_020de7e8;

typedef struct UnkPkt_020de7e8 {
    u8 pad0[4];
    u16 count;  /* 0x4 */
    u16 stride; /* 0x6 */
    u8 pad8[2];
    u8 data[1]; /* 0xa */
} UnkPkt_020de7e8;

typedef struct UnkSub_020de7e8 {
    u8 pad000[0x182];
    u16 aidBits;    /* 0x182 */
} UnkSub_020de7e8;

typedef struct UnkWork_020de7e8 {
    u32 f0;
    UnkSub_020de7e8 *sub;   /* 0x4 */
} UnkWork_020de7e8;

UnkWork_020de7e8 *WMi_GetSystemWork(void);
s32 WMi_CheckInitialized(void);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on

UnkEnt_020de7e8 *WM_ReadMPData(UnkPkt_020de7e8 *p, u32 aid) {
    UnkEnt_020de7e8 *ent[15];
    UnkWork_020de7e8 *w = WMi_GetSystemWork();
    int i;
    if (WMi_CheckInitialized() != 0) {
        return NULL;
    }
    if (aid < 1 || aid > 15) {
        return NULL;
    }
    DC_InvalidateRange(&w->sub->aidBits, 2);
    if (!(w->sub->aidBits & (1 << aid))) {
        return NULL;
    }
    if (p->count == 0 || p->count > 15) {
        return NULL;
    }
    ent[0] = (UnkEnt_020de7e8 *)p->data;
    i = 0;
    do {
        if (aid == ent[i]->aid) {
            return ent[i];
        }
        i++;
        ent[i] = (UnkEnt_020de7e8 *)((u32)ent[i - 1] + p->stride);
    } while (i < *(volatile u16 *)&p->count);
    return NULL;
}

#pragma thumb reset
