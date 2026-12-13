#include <nitro/types.h>

typedef struct { s8 x; s8 y; } Dir_0208d204;
typedef struct { u8 pad0[7]; u8 b7; } Info_0208d204;
typedef struct { u8 pad0[8]; Info_0208d204 *f8; } Def_0208d204;
typedef struct { Def_0208d204 *f0; } Ent_0208d204;
typedef struct {
    u8 pad0[0x18];
    u8 f18[4];
    Ent_0208d204 *f1c;
} UnkStruct_0208d204;

void func_020c56a0(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, Dir_0208d204 d);

#pragma thumb on

void func_0208d204(UnkStruct_0208d204 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    Ent_0208d204 *e = self->f1c;
    Dir_0208d204 d = {0, 0};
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
    func_020c56a0(self->f18, a1, a2, a3, a4, a5, a6, a7, d);
}

#pragma thumb reset
