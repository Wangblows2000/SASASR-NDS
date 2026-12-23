/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ip_islocal();
extern u8 wfailed[];

s32 get_targetip(s32 p0) {
    s32 t0 = ip_islocal();
    s32 v1 = (s32)p0;
    if (t0 == 0) {
        v1 = *(u32 *)((u8 *)wfailed + 0x2c);
    }
    return v1;
}

#pragma thumb reset
