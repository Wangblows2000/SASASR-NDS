#include <nitro/types.h>
typedef struct { u8 *p0; u32 *p4; u8 pad[8]; u32 f10; } UnkStruct_020ce66c;
void func_020ce66c(UnkStruct_020ce66c *o, u8 ch, u32 v) {
    o->f10 = 0;
    *o->p0 = ch;
    *o->p4 = v;
}
