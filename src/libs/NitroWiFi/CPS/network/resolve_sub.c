/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPS_SocUse();
s32 CPS_SocDatagramMode();
s32 CPS_SocBind();
s32 resolve_common();
s32 CPS_SocRelease();

s32 resolve_sub(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 == 0) {
        return -1;
    }
    CPS_SocUse(p0);
    CPS_SocDatagramMode();
    CPS_SocBind(0, 0x35, p1);
    s32 t0 = resolve_common(p0, 1, p2, 0, 0);
    CPS_SocRelease();
    return t0;
}

#pragma thumb reset
