#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0202d19c;

typedef struct UnkStruct_0202d19c_p {
    u8 pad0[4];
    Vec_0202d19c pos;
    u8 pad10[0x13c - 0x10];
    s32 f13c;
} UnkStruct_0202d19c_p;

typedef struct {
    u8 pad0[4];
    Vec_0202d19c pos;
    u8 pad10[0x690 - 0x10];
    s32 f690;
    s32 f694;
    UnkStruct_0202d19c_p *f698;
    u8 pad69c[0x834 - 0x69c];
    s32 f834;
} UnkStruct_0202d19c;

#pragma thumb on
#define ABS_0202d19c(a) ((a) < 0 ? -(a) : (a))
#define MAX_0202d19c(a, b) ((a) >= (b) ? (a) : (b))

void Racer_UpdateNearestTrap(UnkStruct_0202d19c *o, UnkStruct_0202d19c_p *p)
{
    s32 d, ax, ay, az, bx, by, bz;
    if (o->f834 == 0) {
        ax = o->pos.x;
        bx = p->pos.x;
        ay = o->pos.y;
        az = o->pos.z;
        by = p->pos.y;
        bz = p->pos.z;
        ax = ABS_0202d19c(ax - bx);
        ay = ABS_0202d19c(ay - by);
        az = ABS_0202d19c(az - bz);
        d = MAX_0202d19c(ax, MAX_0202d19c(ay, az));
        if (d < o->f694) {
            o->f690 = p->f13c;
            o->f698 = p;
            o->f694 = d;
        }
    }
}
#pragma thumb reset
