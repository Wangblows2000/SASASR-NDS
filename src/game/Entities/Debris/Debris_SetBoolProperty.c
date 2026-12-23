#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0200edf8;
typedef struct {
    Vec_0200edf8 pos;
    s32 fc;
    Vec_0200edf8 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_0200edf8;
typedef struct { u32 v; } Id_0200edf8;
typedef struct {
    u32 f0;
    Id_0200edf8 f4;
    Id_0200edf8 f8;
} Ids_0200edf8;
typedef struct {
    u8 pad0[4];
    Vec_0200edf8 pos;
    u8 pad10[0x148 - 0x10];
    u8 f148;
} UnkStruct_0200edf8;

extern void *gTrack;
extern Ids_0200edf8 kDebrisPropCone;
BOOL Track_Raycast(void *w, Vec_0200edf8 *start, Vec_0200edf8 *dir, s32 a, Hit_0200edf8 *hit, fx32 len);

#pragma thumb on

void Debris_SetBoolProperty(UnkStruct_0200edf8 *self, Id_0200edf8 id, u8 v) {
    if (id.v == kDebrisPropCone.f4.v && v) {
        Hit_0200edf8 hit;
        Vec_0200edf8 dir;
        dir.y = -0x1000;
        dir.x = 0;
        dir.z = 0;
        if (Track_Raycast(gTrack, &self->pos, &dir, 1, &hit, 0)) {
            self->pos.x = hit.pos.x;
            self->pos.y = hit.pos.y;
            self->pos.z = hit.pos.z;
        }
    } else if (id.v == kDebrisPropCone.f8.v) {
        self->f148 = v;
    }
}

#pragma thumb reset
