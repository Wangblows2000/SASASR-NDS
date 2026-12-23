#include <nitro/types.h>

void MIi_CpuClearFast(u32 value, void *dst, u32 size);

#pragma thumb on
void ClearChar(u32 *buf, s32 x, s32 y, s32 w, s32 h, u32 value, s32 bpp)
{
    if (w == 8 && h == 8) {
        MIi_CpuClearFast(value, buf, bpp << 3);
        return;
    }
    if (bpp == 4) {
        u32 xs = x << 2;
        u32 rs = 32 - (xs + (w << 2));
        u32 mask = ((0xffffffff >> xs) << (xs + rs)) >> rs;
        u32 v;
        u32 *p;
        u32 inv;
        u32 *end;
        v = value & mask;
        inv = ~mask;
        p = buf + y;
        end = p + h;
        while (p < end) {
            *p = (*p & inv) | v;
            p++;
        }
    } else {
        u32 xs = x << 3;
        u32 rs = 64 - (xs + (w << 3));
        u32 t = 0xffffffff >> xs;
        u32 lo;
        u32 hi;
        u32 vlo;
        u32 vhi;
        u32 ilo;
        u32 ihi;
        u32 *end;
        if (rs >= 32) {
            lo = (t << (xs + (rs - 32))) >> (rs - 32);
        } else {
            lo = t << xs;
        }
        hi = 0xffffffff << rs;
        if (xs >= 32) {
            xs -= 32;
            hi = (hi >> (xs + rs)) << xs;
        } else {
            hi = hi >> rs;
        }
        vlo = value & lo;
        vhi = value & hi;
        ilo = ~lo;
        ihi = ~hi;
        buf += y * 2;
        end = buf + h * 2;
        while (buf < end) {
            buf[0] = (buf[0] & ilo) | vlo;
            buf[1] = (buf[1] & ihi) | vhi;
            buf += 2;
        }
    }
}
#pragma thumb reset
