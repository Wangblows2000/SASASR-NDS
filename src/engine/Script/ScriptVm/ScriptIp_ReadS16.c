#include <nitro/types.h>
#pragma thumb on
s16 ScriptIp_ReadS16(s8 **pp) {
    s8 *p = *pp;
    *pp = p + 2;
    return (s16)((p[1] << 8) | (u8)p[0]);
}
#pragma thumb reset
