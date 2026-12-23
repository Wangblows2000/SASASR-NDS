#include <nitro/types.h>
#include "libs/NitroSystem/snd/fader.h"
#include "engine/Audio/iSAL1_Streamer_DS.h"

#pragma thumb on

void NNSi_SndFaderInit(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

void NNSi_SndFaderSet(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())NNSi_SndFaderGet)();
    *(u32 *)p0 = t0;
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0xc) = p2;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

s32 NNSi_SndFaderGet(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    if (t1 >= t0) {
        return *(u32 *)((u8 *)p0 + 0x4);
    }
    s32 t2 = *(u32 *)p0;
    s32 t3 = ((s32 (*)())_s32_div_f)((t1 * (*(u32 *)((u8 *)p0 + 0x4) - *(u32 *)p0)), t0, t1);
    return (t2 + t3);
}

void NNSi_SndFaderUpdate(NNSSndFader *o) {
    if (o->counter < o->frame) {
        o->counter++;
    }
}

BOOL NNSi_SndFaderIsFinished(NNSSndFader *o) {
    if (o->counter >= o->frame) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset

