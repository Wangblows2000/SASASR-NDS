#include <nitro/types.h>
#pragma thumb on
typedef struct { fx32 x, y, z; } UnkVec_02049f9c;
typedef struct {
    u8 pad0[0xc];
    UnkVec_02049f9c fc;
    u8 pad18[0x24];
    UnkVec_02049f9c f3c;
    u8 pad48[0x18];
    UnkVec_02049f9c f60;
    u8 f6c[4];
} UnkStruct_02049f9c;
extern UnkVec_02049f9c gVecZero;
void FrontEndTween_Update(void *);
void MTX_Identity33_(void *);
void FrontEndModel_MakeRotation(UnkStruct_02049f9c *, void *, UnkVec_02049f9c *);
static inline BOOL VecEq_02049f9c(const UnkVec_02049f9c *a, const UnkVec_02049f9c *b) {
    return a->x == b->x && a->y == b->y && a->z == b->z;
}
void FrontEndModel_Update(UnkStruct_02049f9c *o) {
    FrontEndTween_Update(o);
    {
        UnkVec_02049f9c *src = &o->fc;
        o->f60.x = src->x;
        o->f60.y = src->y;
        o->f60.z = src->z;
    }
    FrontEndTween_Update((u8 *)o + 0x30);
    {
        UnkVec_02049f9c *a = &o->f3c;
        if (a->x == gVecZero.x && a->y == gVecZero.y && a->z == gVecZero.z) {
            MTX_Identity33_(o->f6c);
        } else {
            UnkVec_02049f9c v = o->f3c;
            FrontEndModel_MakeRotation(o, o->f6c, &v);
        }
    }
}
#pragma thumb reset
