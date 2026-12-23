/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCL_SocketIsInvalid();
s32 SOCLi_ExecBindCommand();

s32 SOCL_Bind(s32 p0, s32 p1) {
    s32 t0 = SOCL_SocketIsInvalid();
    if (t0 != 0) {
        return -28;
    }
    s32 v1 = 0;
    if ((s32)p0 != 0) {
        s32 v2 = v1;
        if ((*(s16 *)((u8 *)p0 + 0xac) & 1) != 0) {
            v2 = 1;
        }
        v1 = v2;
    }
    if (v1 == 0) {
        return -39;
    }
    if ((*(s16 *)((u8 *)p0 + 0xac) & 2) != 0) {
        return -7;
    }
    *(u16 *)((u8 *)p0 + 0xb0) = p1;
    if (*(s8 *)((u8 *)p0 + 0xaf) == 1) {
        s32 t3 = SOCLi_ExecBindCommand(p0);
        return t3;
    }
    return 0;
}

#pragma thumb reset
