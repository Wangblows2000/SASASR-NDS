/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptTypeHandlers[];
extern u8 sNextScriptTypeId[];
s32 ScriptTypeHandler_SetTypeId();

s32 ScriptTypeHandler_Register(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p1 << 2));
    if (t0 != 0) {
        s32 t1 = *(u32 *)sNextScriptTypeId;
        s32 t2 = (*(u32 *)sNextScriptTypeId << 2);
        *(u32 *)((u8 *)sScriptTypeHandlers + t2) = t0;
        ScriptTypeHandler_SetTypeId(t0, t1, t2);
        *(u32 *)sNextScriptTypeId = (*(u32 *)sNextScriptTypeId + 0x1);
    }
    *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p1 << 2)) = p0;
    return (s32)p1;
}

#pragma thumb reset
