#include <nitro/types.h>
typedef struct { u32 pad[2]; s32 v[3]; } UnkStruct_020c1b24;
#pragma thumb on
void NNS_G2dInitImagePaletteProxy(UnkStruct_020c1b24 *p) {
    s32 i;
    for (i = 0; i < 3; i++) p->v[i] = -1;
}
#pragma thumb reset
