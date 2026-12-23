#include <nitro/types.h>

#pragma thumb on

typedef struct UnkChr_020c360c {
    u16 unk0;
    u16 unk2;
    u32 fmt;
    u32 unk8;
    u32 unkc;
    u32 size;
    void *data;
} UnkChr_020c360c;

typedef struct UnkPos_020c360c {
    u16 unk0;
    u16 w;
    u16 h;
} UnkPos_020c360c;

extern vu16 *kBGnCntAddr_g2di_BGManipulator[];
extern u32 GXi_DmaId;
void DC_FlushRange(const void *addr, u32 size);
void MIi_DmaCopy16(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);

static inline u32 GetDmaNo(void) {
    u32 n = GXi_DmaId;
    if (n > 3) {
        n = (u32)-1;
    }
    return n;
}

static inline void LoadChar(s32 bg, const void *src, u32 offset, u32 size) {
    u8 *dst;
    u32 base;
    u32 vram;
    u32 dma;
    base = ((*kBGnCntAddr_g2di_BGManipulator[bg] & 0x3c) >> 2) << 14;
    if (bg <= 3) {
        vram = (((*(vu32 *)0x04000000 & 0x07000000) >> 24) << 16) + 0x06000000;
    } else {
        vram = 0x06200000;
    }
    dst = (u8 *)(base + vram);
    dma = GetDmaNo();
    if (dma != (u32)-1) {
        MIi_DmaCopy16(dma, src, dst + offset, size, TRUE);
    } else {
        MIi_CpuCopy16(src, dst + offset, size);
    }
}

void LoadBGCharacter(s32 bg, const UnkChr_020c360c *chr, const UnkPos_020c360c *pos) {
    u32 offset = 0;
    if (pos != 0) {
        u32 n = pos->w * pos->h;
        offset = n * (chr->fmt == 4 ? 0x40 : 0x20);
    }
    DC_FlushRange(chr->data, chr->size);
    LoadChar(bg, chr->data, offset, chr->size);
}

#pragma thumb reset
