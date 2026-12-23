#include <nitro/types.h>
#include "libs/MSL/common/mem_funcs.h"

#pragma thumb on
void __fill_mem(void *dst, int val, u32 n) {
    u8 *d = (u8 *)dst;
    u32 v = (u8)val;
    u32 k;

    if (n >= 32) {
        k = (-(u32)d) & 3;
        if (k != 0) {
            n -= k;
            do {
                *d++ = v;
            } while (--k);
        }
        if (v != 0) {
            v |= (v << 24) | (v << 16) | (v << 8);
        }
        k = n >> 5;
        if (k != 0) {
            do {
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
                *((u32 *)d)++ = v;
            } while (--k);
        }
        k = (n & 31) >> 2;
        if (k != 0) {
            do {
                *((u32 *)d)++ = v;
            } while (--k);
        }
        n &= 3;
    }
    if (n != 0) {
        do {
            *d++ = v;
        } while (--n);
    }
}
#pragma thumb reset
