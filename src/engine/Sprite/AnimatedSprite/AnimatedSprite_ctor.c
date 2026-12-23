#include <nitro/types.h>

extern u8 AnimatedSprite_vtable[];

typedef struct {
    void *vt;
    u8 pad4[0x40];
    s32 f44;
    s32 f48;
} UnkStruct_0203dd74;

void *Sprite_ctorBase(void *p, s32 a, s32 b, s32 c);

#pragma thumb on
UnkStruct_0203dd74 *AnimatedSprite_ctor(UnkStruct_0203dd74 *p, s32 a, s32 b, s32 c, s32 d)
{
    Sprite_ctorBase(p, a, b, c);
    p->vt = AnimatedSprite_vtable;
    p->f44 = d;
    p->f48 = 0;
    return p;
}
#pragma thumb reset
