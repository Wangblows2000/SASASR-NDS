/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c000[];
s32 ScriptTypeHandler_ctor();
extern u8 ScriptArrayType_vtable[];

s32 ScriptArrayType_ctor(u8 *p0) {
    ScriptTypeHandler_ctor(p0, data_0210c000, 8);
    *(u32 *)p0 = (u32)ScriptArrayType_vtable;
    return (s32)p0;
}

#pragma thumb reset
