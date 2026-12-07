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
extern UnkVec_02049f9c data_02107b84;
void func_02049440(void *);
void func_020cc6a8(void *);
void func_02049e34(UnkStruct_02049f9c *, void *, UnkVec_02049f9c *);
static inline BOOL VecEq_02049f9c(const UnkVec_02049f9c *a, const UnkVec_02049f9c *b) {
    return a->x == b->x && a->y == b->y && a->z == b->z;
}
void func_02049f9c(UnkStruct_02049f9c *o) {
    func_02049440(o);
    {
        UnkVec_02049f9c *src = &o->fc;
        o->f60.x = src->x;
        o->f60.y = src->y;
        o->f60.z = src->z;
    }
    func_02049440((u8 *)o + 0x30);
    {
        UnkVec_02049f9c *a = &o->f3c;
        if (a->x == data_02107b84.x && a->y == data_02107b84.y && a->z == data_02107b84.z) {
            func_020cc6a8(o->f6c);
        } else {
            UnkVec_02049f9c v = o->f3c;
            func_02049e34(o, o->f6c, &v);
        }
    }
}
#pragma thumb reset
