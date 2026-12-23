#include <nitro/types.h>
#pragma thumb on
typedef struct { s32 n; s32 cap; void **data; } UnkArr_0204a024;
typedef struct { UnkArr_0204a024 a; UnkArr_0204a024 b; s32 f18; } UnkStruct_0204a024;
void *_Znam(u32 size);
UnkStruct_0204a024 *TextureSetupQueue_ctor(UnkStruct_0204a024 *o) {
    o->a.n = 0;
    o->a.cap = 6;
    o->a.data = _Znam(o->a.cap * 4);
    o->b.n = 0;
    o->b.cap = 6;
    o->b.data = _Znam(o->b.cap * 4);
    o->f18 = 0;
    return o;
}
#pragma thumb reset
