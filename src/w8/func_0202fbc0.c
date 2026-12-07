#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
} UnkSnd_0202fbc0;

typedef struct {
    s32 f0;
    UnkSnd_0202fbc0 *f4;
} UnkEnt_0202fbc0;

typedef struct {
    UnkEnt_0202fbc0 tab[32];
} UnkStruct_0202fbc0;

typedef struct {
    s32 f0;
    void **f4;
} UnkGlob_0202fbc0;

extern s32 data_021067c8[];
extern u8 data_02114eb8[];
extern UnkGlob_0202fbc0 data_02114eb0;

void func_02003250(UnkSnd_0202fbc0 *, void *, s32);

#pragma thumb on
void func_0202fbc0(UnkStruct_0202fbc0 *o, s32 idx)
{
    s32 i;
    UnkSnd_0202fbc0 *p;
    s32 best;
    s32 minv;
    s32 t;
    p = o->tab[idx].f4;
    best = -1;
    minv = 1000000;
    if (p != NULL) {
        t = p->f1c;
        for (i = 0; i < 8; i++) {
            if (data_02114eb8[i] == 0 && data_021067c8[i] >= t && data_021067c8[i] < minv) {
                best = i;
                minv = data_021067c8[i];
            }
        }
        if (best >= 0) {
            func_02003250(p, data_02114eb0.f4[best], data_021067c8[best]);
            data_02114eb8[best] = 1;
        }
    }
}
#pragma thumb reset
