// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 key;
    u8 pad8[0x5c];
} UnkStruct_02062b60_Ent;

typedef struct {
    u32 f0;
    UnkStruct_02062b60_Ent *ent;
    u16 count;
} UnkStruct_02062b60;

void UiKeyframe_Copy(void *d, const void *s);
void UiParticleKeyframe_Copy(void *d, const void *s);

#pragma thumb on
void UiKeyframeTrack_EvaluateParticle(UnkStruct_02062b60 *t, void *out, void *out2, u32 key) {
    u32 last;
    u32 lo;
    u32 i;
    u32 hi;
    UnkStruct_02062b60_Ent *e;
    if (t->count == 1) {
        UiKeyframe_Copy(out, t->ent);
        UiParticleKeyframe_Copy(out2, t->ent);
        return;
    }
    lo = 0;
    last = t->count - 1;
    hi = last;
    if (hi > 10) {
        while (lo <= hi) {
            i = (lo + hi) >> 1;
            e = &t->ent[i];
            if (key > e->key && key > e[1].key) {
                lo = i + 1;
            } else if (key < e->key) {
                hi = i - 1;
            } else {
                break;
            }
        }
    } else {
        for (i = lo; i <= hi; i++) {
            e = &t->ent[i];
            if (i + 1 <= hi && e[1].key >= key) {
                break;
            }
        }
    }
    if (key > e->key && i < last) {
        return;
    }
    UiKeyframe_Copy(out, e);
    UiParticleKeyframe_Copy(out2, e);
}
#pragma thumb reset
