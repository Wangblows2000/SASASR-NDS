// bss: 0x02126df8-0x02126e34
#include <nitro/types.h>

typedef struct {
    u8 pad0[0x38];
    u32 numWaves;
} UnkWaveArc_020c7cd0;

UnkWaveArc_020c7cd0 sWaveArcHeader = {0};

UnkWaveArc_020c7cd0 *NNS_SndArcGetFileAddress(s32 no);
s32 NNS_SndArcReadFile(s32 no, void *buf, s32 size, s32 ofs);
u32 NNS_SndArcGetCurrent(void);
UnkWaveArc_020c7cd0 *NNS_SndHeapAlloc(void *heap, u32 size, void (*cb)(void *), u32 arg, s32 no);
void WaveArcTableDisposeCallback(void *arg);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void MI_CpuFill8(u32 val, void *dst, u32 size);
void DC_StoreRange(const void *addr, u32 size);
void NNS_SndArcSetFileAddress(s32 no, void *data);

#pragma thumb on
UnkWaveArc_020c7cd0 *LoadWaveArcTable(s32 no, void *heap, BOOL flag)
{
    u32 sz;
    UnkWaveArc_020c7cd0 *p;
    u32 tbl;
    u32 group;
    s32 rd;

    p = NNS_SndArcGetFileAddress(no);
    if (p == NULL) {
        group = 0;
        if (NNS_SndArcReadFile(no, &sWaveArcHeader, 0x3c, 0) != 0x3c) {
            return (UnkWaveArc_020c7cd0 *)group;
        }
        tbl = sWaveArcHeader.numWaves * 4;
        {
            u32 two = tbl * 2;
            sz = two + 0x3c;
        }
        if (heap == NULL) {
            return (UnkWaveArc_020c7cd0 *)group;
        }
        if (flag) {
            group = NNS_SndArcGetCurrent();
        }
        p = NNS_SndHeapAlloc(heap, sz + 0x20, WaveArcTableDisposeCallback, group, no);
        if (p == NULL) {
            return NULL;
        }
        rd = NNS_SndArcReadFile(no, p, tbl + 0x3c, 0);
        if (rd != tbl + 0x3c) {
            return NULL;
        }
        MI_CpuCopy8((u8 *)p + 0x3c, (u8 *)p + 0x3c + p->numWaves * 4, tbl);
        MI_CpuFill8((u32)((u8 *)p + 0x3c), 0, tbl);
        DC_StoreRange(p, sz);
        if (flag) {
            NNS_SndArcSetFileAddress(no, p);
        }
    }
    return p;
}
#pragma thumb reset
