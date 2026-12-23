/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 VMRefString_Create();

s32 ScriptValue_ctorText(u8 *p0, s32 p1) {
    s32 t0 = VMRefString_Create(p1);
    *(u32 *)p0 = (t0 + 0x2);
    return (s32)p0;
}

#pragma thumb reset
