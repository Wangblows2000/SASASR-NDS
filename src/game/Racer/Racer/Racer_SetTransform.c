#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0202c9cc;
typedef struct { s32 m[9]; } Mtx_0202c9cc;

typedef struct {
    u8 pad0[4];
    Vec_0202c9cc pos;
    Mtx_0202c9cc m10;
    u8 pad34[0x9dc - 0x34];
    Mtx_0202c9cc m9dc;
    u8 pada00[0xa0c - 0xa00];
    Mtx_0202c9cc ma0c;
} UnkStruct_0202c9cc;

void Vehicle_ResetMotion(UnkStruct_0202c9cc *o);

#pragma thumb on
void Racer_SetTransform(UnkStruct_0202c9cc *o, Vec_0202c9cc *pos, Mtx_0202c9cc *m)
{
    o->pos.x = pos->x;
    o->pos.y = pos->y;
    o->pos.z = pos->z;
    o->ma0c = *m;
    o->m9dc = o->ma0c;
    o->m10 = o->m9dc;
    Vehicle_ResetMotion(o);
}
#pragma thumb reset
