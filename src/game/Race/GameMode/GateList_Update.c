#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x64];
    s32 f64;
} UnkObj_02021150;

extern void *gRace;
s32 GateList_FindTouched(UnkObjList_02020ee8 *, void *);
void STAudio_Play(u32, s32, s32);
s32 Race_GetTimer(void *);
void Race_SetTimer(void *, s32, s32);
void GateList_SetPassed(UnkObjList_02020ee8 *, s32);

s32 GateList_Update(UnkObjList_02020ee8 *p, void *arg) {
    s32 idx = GateList_FindTouched(p, arg);
    if (idx != -1) {
        s32 n = ((UnkObj_02021150 *)p->items[idx])->f64;
        s32 t;
        if (n > 0) {
            STAudio_Play(0x9dcfa1d2, 0, 0);
        } else {
            STAudio_Play(0x330c48b6, 0, 0);
        }
        t = Race_GetTimer(gRace);
        t += n * 60;
        if (t < 1) {
            t = 1;
        }
        Race_SetTimer(gRace, t, 1);
        GateList_SetPassed(p, idx);
    }
    return idx;
}

#pragma thumb reset
