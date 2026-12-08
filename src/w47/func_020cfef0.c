#include <nitro/types.h>

#pragma thumb on

extern u16 data_021294e6;
void func_020d85f8(u16 mask, u16 id);

u32 func_020cfef0(u16 *p) {
    u32 mask = *p;
    *p = 0;
    if (mask & 0x001) {
        *(vu8 *)0x04000240 = 0;
    }
    if (mask & 0x002) {
        *(vu8 *)0x04000241 = 0;
    }
    if (mask & 0x004) {
        *(vu8 *)0x04000242 = 0;
    }
    if (mask & 0x008) {
        *(vu8 *)0x04000243 = 0;
    }
    if (mask & 0x010) {
        *(vu8 *)0x04000244 = 0;
    }
    if (mask & 0x020) {
        *(vu8 *)0x04000245 = 0;
    }
    if (mask & 0x040) {
        *(vu8 *)0x04000246 = 0;
    }
    if (mask & 0x080) {
        *(vu8 *)0x04000248 = 0;
    }
    if (mask & 0x100) {
        *(vu8 *)0x04000249 = 0;
    }
    func_020d85f8((u16)mask, data_021294e6);
    return mask;
}

#pragma thumb reset
