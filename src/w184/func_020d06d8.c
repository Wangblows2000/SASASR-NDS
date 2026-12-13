#include <nitro/types.h>
typedef struct { u8 pad[0x18]; u32 a; u8 pad2[0x1c]; u32 b; } UnkStruct_020d06d8_sub;
typedef struct { u8 pad[0x14]; UnkStruct_020d06d8_sub s; } UnkStruct_020d06d8;
void func_020d0f70(UnkStruct_020d06d8 *o);
#pragma thumb on
void func_020d06d8(UnkStruct_020d06d8 *o) {
    u32 a;
    u32 b;
    UnkStruct_020d06d8_sub *s;
    s = &o->s;
    a = s->a;
    b = s->b;
    s->a = 0;
    s->b = 0;
    func_020d0f70(o);
    s->a = a;
    s->b = b;
}
#pragma thumb reset
