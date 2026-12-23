/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptIp_ReadU8(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)p0 = (*(u32 *)p0 + 0x1);
    return *(u8 *)t0;
}

#pragma thumb reset
