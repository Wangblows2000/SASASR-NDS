#include <nitro/types.h>

#pragma thumb on

extern u8 AnimatedSprite_vtable[];

typedef struct {
    void *vt;
    u8 pad4[0x40];
    void *f44;
} UnkStruct_0203dd90;

void CellAnim_dtor(void *);
void _ZdlPv(void *);
void Sprite_dtorBase(void *);

UnkStruct_0203dd90 *AnimatedSprite_dtor(UnkStruct_0203dd90 *p) {
    void *x;
    p->vt = AnimatedSprite_vtable;
    x = p->f44;
    if (x != NULL) {
        if (x != NULL) {
            CellAnim_dtor(x);
            _ZdlPv(x);
        }
        p->f44 = NULL;
    }
    Sprite_dtorBase(p);
    return p;
}

#pragma thumb reset
