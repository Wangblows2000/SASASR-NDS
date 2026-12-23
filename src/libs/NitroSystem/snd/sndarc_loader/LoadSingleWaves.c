#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} UnkIter_020c7efc;

typedef struct {
    u8 type;
    u8 pad1;
    u16 waveIdx;
    u16 waveArc;
    u8 pad6[6];
} UnkInst_020c7efc;

UnkIter_020c7efc SND_GetFirstInstDataPos(void);
BOOL SND_GetNextInstData(void *bank, UnkInst_020c7efc *inst, UnkIter_020c7efc *it);
BOOL LoadSingleWave(void *arc, u32 idx, u32 fileIdx, void *heap);

BOOL LoadSingleWaves(void *arc, void *bank, u32 waveArc, u32 fileIdx, void *heap) {
    UnkInst_020c7efc inst;
    UnkIter_020c7efc it = SND_GetFirstInstDataPos();
    if (bank == NULL) {
        return FALSE;
    }
    while (SND_GetNextInstData(bank, &inst, &it)) {
        if (inst.type == 1 && waveArc == inst.waveArc) {
            if (!LoadSingleWave(arc, inst.waveIdx, fileIdx, heap)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
