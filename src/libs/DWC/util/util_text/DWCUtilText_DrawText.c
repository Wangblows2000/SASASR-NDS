#include <nitro/types.h>

typedef struct { s8 x; s8 y; } Dir_0208d0f8;
typedef struct { u8 pad0[7]; u8 b7; } Info_0208d0f8;
typedef struct { u8 pad0[8]; Info_0208d0f8 *f8; } Def_0208d0f8;
typedef struct { Def_0208d0f8 *f0; } Ent_0208d0f8;
typedef struct {
    u8 pad0[0x18];
    u8 f18[4];
    Ent_0208d0f8 *f1c;
} UnkStruct_0208d0f8;

void NNSi_G2dTextCanvasDrawText(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, Dir_0208d0f8 d);

#pragma thumb on

void DWCUtilText_DrawText(UnkStruct_0208d0f8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    Ent_0208d0f8 *e = self->f1c;
    Dir_0208d0f8 d = {0, 0};
    switch (e->f0->f8->b7) {
    case 0:
    case 7:
        d.x = 1;
        break;
    case 1:
    case 2:
        d.y = 1;
        break;
    case 3:
    case 4:
        d.x = -1;
        break;
    case 5:
    case 6:
        d.y = -1;
        break;
    }
    NNSi_G2dTextCanvasDrawText(self->f18, a1, a2, a3, a4, a5, d);
}

#pragma thumb reset
