#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x2c]; u32 f2c; u8 f30; } UnkSub_0204ba84;
typedef struct { u32 f0; u32 f4; UnkSub_0204ba84 sub; u8 pad3c[4]; u32 f40; u32 f44; } UnkStruct_0204ba84;
void ScriptThread_ctor(UnkSub_0204ba84 *);
UnkStruct_0204ba84 *ScriptSlot_ctor(UnkStruct_0204ba84 *o) {
    UnkSub_0204ba84 *s = &o->sub;
    ScriptThread_ctor(s);
    s->f2c = 0;
    s->f30 = 1;
    o->f40 = 0;
    o->f44 = 0;
    return o;
}
#pragma thumb reset
