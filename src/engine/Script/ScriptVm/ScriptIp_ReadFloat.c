#include <nitro/types.h>
#pragma thumb on
u32 ScriptIp_ReadFloat(s8 **pp) {
    s8 *p = *pp;
    u32 v;
    *pp = p + 4;
    v = 0;
    v |= (p[3] << 24) & 0xff000000;
    v |= (p[2] << 16) & 0x00ff0000;
    v |= (p[1] << 8) & 0x0000ff00;
    v |= (u8)p[0];
    return v;
}
#pragma thumb reset
