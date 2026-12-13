#include <nitro/types.h>
typedef struct { void *a; void *b; } UnkStruct_020cbf94_sub;
typedef struct {
    u8 pad0[4];
    void *p4;
    void *p8;
    u32 flags;
    u8 pad10[0x10];
    u8 buf[0x10];
    UnkStruct_020cbf94_sub sub;
} UnkStruct_020cbf94;
s32 func_020cbd1c(UnkStruct_020cbf94 *o, s32 cmd, s32 n);
#pragma thumb on
s32 func_020cbf94(void *a, UnkStruct_020cbf94 *o, void *b) {
    UnkStruct_020cbf94_sub *sub = &o->sub;
    s32 r;
    sub->b = b;
    sub->a = a;
    r = func_020cbd1c(o, 6, 1);
    if (r == 0) {
        o->flags = (o->flags | 0x10) & ~0x20;
        o->p8 = a;
        o->p4 = o->buf;
    }
    return r;
}
#pragma thumb reset
