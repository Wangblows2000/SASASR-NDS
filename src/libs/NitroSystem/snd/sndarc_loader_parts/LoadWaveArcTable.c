// bss: 0x02126df8-0x02126e34
#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc_loader.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/sndarc.h"

UnkWaveArc_020c7cd0 sWaveArcHeader = {0};

#pragma thumb on
UnkWaveArc_020c7cd0 *LoadWaveArcTable(s32 no, void *heap, BOOL flag)
{
    u32 sz;
    UnkWaveArc_020c7cd0 *p;
    u32 tbl;
    u32 group;
    s32 rd;

    p = (UnkWaveArc_020c7cd0 *)NNS_SndArcGetFileAddress(no);
    if (p == NULL) {
        group = 0;
        if (NNS_SndArcReadFile(no, (u8 *)&sWaveArcHeader, 0x3c, 0) != 0x3c) {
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
        p = ((UnkWaveArc_020c7cd0 * (*)(void *, u32, void (*)(void *), u32, s32))NNS_SndHeapAlloc)(heap, sz + 0x20, ((void (*)(void *))WaveArcTableDisposeCallback), group, no);
        if (p == NULL) {
            return NULL;
        }
        rd = NNS_SndArcReadFile(no, (u8 *)p, tbl + 0x3c, 0);
        if (rd != tbl + 0x3c) {
            return NULL;
        }
        MI_CpuCopy8((u8 *)p + 0x3c, (u8 *)p + 0x3c + p->numWaves * 4, tbl);
        MI_CpuFill8((void *)(u32)((u8 *)p + 0x3c), 0, tbl);
        DC_StoreRange(p, sz);
        if (flag) {
            NNS_SndArcSetFileAddress(no, (s32)p);
        }
    }
    return p;
}
#pragma thumb reset
