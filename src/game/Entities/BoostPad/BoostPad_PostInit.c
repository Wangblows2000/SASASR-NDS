#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0200e41c;
typedef struct { u8 pad[0x34]; Vec_0200e41c s; } UnkStruct_0200e41c;

void BoostPad_PlaceOnTrack(UnkStruct_0200e41c *p);

static inline void Set(u32 *d, u32 v)
{
    *d = v;
}

static inline void SetScale(UnkStruct_0200e41c *p, const Vec_0200e41c *v)
{
    p->s.x = v->x;
    p->s.y = v->y;
    p->s.z = v->z;
}

#pragma thumb on
BOOL BoostPad_PostInit(UnkStruct_0200e41c *p)
{
    Vec_0200e41c v;
    Set((u32 *)&v.x, 0x1000);
    Set((u32 *)&v.y, 0x1000);
    Set((u32 *)&v.z, 0x1000);
    SetScale(p, &v);
    BoostPad_PlaceOnTrack(p);
    return TRUE;
}
#pragma thumb reset
