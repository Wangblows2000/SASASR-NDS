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

UnkIter_020c7efc func_020d99e0(void);
BOOL func_020d99f0(void *bank, UnkInst_020c7efc *inst, UnkIter_020c7efc *it);
BOOL func_020c7e6c(void *arc, u32 idx, u32 fileIdx, void *heap);

BOOL func_020c7efc(void *arc, void *bank, u32 waveArc, u32 fileIdx, void *heap) {
    UnkInst_020c7efc inst;
    UnkIter_020c7efc it = func_020d99e0();
    if (bank == NULL) {
        return FALSE;
    }
    while (func_020d99f0(bank, &inst, &it)) {
        if (inst.type == 1 && waveArc == inst.waveArc) {
            if (!func_020c7e6c(arc, inst.waveIdx, fileIdx, heap)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
