#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc_loader.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/snd/snd_bank.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/sndarc.h"

typedef struct UnkIter_020c7efc UnkIter_020c7efc;

struct UnkIter_020c7efc {
    u32 a;
    u32 b;
};

#pragma thumb on

void func_020c7d98(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        s32 t0 = OS_DisableInterrupts();
        s32 t1 = NNS_SndArcSetCurrent(p1);
        s32 t2 = NNS_SndArcGetFileAddress(p2);
        if ((s32)p0 == t2) {
            NNS_SndArcSetFileAddress(p2, 0);
        }
        NNS_SndArcSetCurrent(t1);
        OS_RestoreInterrupts(t0);
    }
}

void SeqDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_InvalidateSeqData(p0, ((s32)p0 + (s32)p1));
}

void BankDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_InvalidateBankData(p0, ((s32)p0 + (s32)p1));
    SND_DestroyBank((W187Bank *)p0);
}

void WaveArcDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_InvalidateWaveData(p0, ((s32)p0 + (s32)p1));
    SND_DestroyWaveArc((SNDWaveArc *)p0);
}

void WaveArcTableDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_DestroyWaveArc((SNDWaveArc *)p0);
}

void SingleWaveDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (s32)SND_GetWaveDataAddress((SNDBankData *)p2, p3);
    if ((s32)p0 == t0) {
        SND_SetWaveDataAddress((SNDBankData *)p2, p3, 0);
    }
    SND_InvalidateWaveData(p0, ((s32)p0 + (s32)p1));
}

BOOL LoadSingleWave(SNDBankData *arc, u32 idx, u32 fileIdx, void *heap) {
    u32 n;
    u32 ofs;
    u32 end;
    u32 size;
    void *p;
    if (SND_GetWaveDataAddress(arc, idx)) {
        return TRUE;
    }
    n = SND_GetWaveDataCount((u8 *)arc);
    ofs = arc->instOffset[arc->instCount + idx];
    if (idx < n - 1) {
        end = arc->instOffset[arc->instCount + idx + 1];
    } else {
        end = arc->fileHeader.fileSize;
    }
    size = end - ofs;
    if (heap == NULL) {
        return FALSE;
    }
    p = NNS_SndHeapAlloc(heap, size + 0x20, ((void (*)(void *, u32, u32, u32))SingleWaveDisposeCallback), (u32)arc, idx);
    if (p == NULL) {
        return FALSE;
    }
    if (NNS_SndArcReadFile(fileIdx, p, size, ofs) != size) {
        return FALSE;
    }
    DC_StoreRange(p, size);
    SND_SetWaveDataAddress(arc, idx, (u32)p);
    return TRUE;
}

BOOL LoadSingleWaves(void *arc, void *bank, u32 waveArc, u32 fileIdx, void *heap) {
    SNDInstData inst;
    UnkIter_020c7efc it = ((UnkIter_020c7efc (*)(void))SND_GetFirstInstDataPos)();
    if (bank == NULL) {
        return FALSE;
    }
    while (SND_GetNextInstData(bank, (UnkOut_020d99f0 *)&inst, (UnkIter_020d99f0 *)&it)) {
        if (inst.type == 1 && waveArc == inst.param.wave[1]) {
            if (!LoadSingleWave(arc, inst.param.wave[0], fileIdx, heap)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset

