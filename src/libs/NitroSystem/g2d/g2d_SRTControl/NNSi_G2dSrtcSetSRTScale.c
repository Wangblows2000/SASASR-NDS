#include <nitro/types.h>
typedef struct { s32 type; s32 a; s32 b; u16 c; u16 d; u16 e; u16 flags; } UnkStruct_020c1db8;
#pragma thumb on
void NNSi_G2dSrtcSetSRTScale(UnkStruct_020c1db8 *p, s32 a, s32 b) {
    if (p->type == 1) {
        p->flags |= 2;
        p->a = a;
        p->b = b;
    }
}
#pragma thumb reset
