#include <nitro/types.h>

#pragma thumb on

void GX_VRAMCNT_SetLCDC_(u32 mask) {
    if (mask & 0x001) {
        *(vu8 *)0x04000240 = 0x80;
    }
    if (mask & 0x002) {
        *(vu8 *)0x04000241 = 0x80;
    }
    if (mask & 0x004) {
        *(vu8 *)0x04000242 = 0x80;
    }
    if (mask & 0x008) {
        *(vu8 *)0x04000243 = 0x80;
    }
    if (mask & 0x010) {
        *(vu8 *)0x04000244 = 0x80;
    }
    if (mask & 0x020) {
        *(vu8 *)0x04000245 = 0x80;
    }
    if (mask & 0x040) {
        *(vu8 *)0x04000246 = 0x80;
    }
    if (mask & 0x080) {
        *(vu8 *)0x04000248 = 0x80;
    }
    if (mask & 0x100) {
        *(vu8 *)0x04000249 = 0x80;
    }
}

#pragma thumb reset
