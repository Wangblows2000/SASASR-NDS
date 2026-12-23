/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wfailed[];

s32 ip_islocal(s32 p0) {
    s32 v0 = 1;
    if ((s32)p0 != -1) {
        s32 v1 = v0;
        if ((s32)p0 != 0x7f000001) {
            s32 v2 = v1;
            if (((s32)p0 & *(u32 *)((u8 *)wfailed + 0x10)) != (*(u32 *)((u8 *)wfailed + 0x50) & *(u32 *)((u8 *)wfailed + 0x10))) {
                v2 = 0;
            }
            v1 = v2;
        }
        v0 = v1;
    }
    return v0;
}

#pragma thumb reset
