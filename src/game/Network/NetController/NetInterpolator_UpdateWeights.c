#include <nitro/types.h>
typedef struct { u8 pad0[0x1c]; s32 min114; s32 maxac; s32 max44; } UnkStruct_021049d8;
typedef struct {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
    s32 f4c;
    u8 pad50[0xac - 0x50];
    s32 fac;
    s32 fb0;
    s32 fb4;
    u8 padb8[0x114 - 0xb8];
    s32 f114;
    s32 f118;
    s32 f11c;
    u8 pad120[0x150 - 0x120];
    s32 f150;
} UnkStruct_0201bdd8;
extern UnkStruct_021049d8 kNetInterpolatorTuning;

#pragma thumb on
void NetInterpolator_UpdateWeights(UnkStruct_0201bdd8 *p, int n) {
    s32 v;
    float f;
    if (n > 0) {
        f = 0.5f + (float)(n << 12);
    } else {
        f = (float)(n << 12) - 0.5f;
    }
    v = p->f48 + (n - p->f4c) * p->f150;
    if (v > kNetInterpolatorTuning.max44) v = 0x800;
    if (v > p->f44) p->f44 = v;
    v = p->fb0 + (n - p->fb4) * p->f150;
    if (v > kNetInterpolatorTuning.maxac) v = 0x800;
    if (v > p->fac) p->fac = v;
    v = p->f118 - ((n - p->f11c) * 2) * p->f150;
    if (v < kNetInterpolatorTuning.min114) v = 0;
    p->f114 = v;
}
#pragma thumb reset
