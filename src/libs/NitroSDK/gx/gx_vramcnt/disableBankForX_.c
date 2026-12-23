#include <nitro/types.h>

#pragma thumb on

extern u16 GXi_VRamLockId;
void OSi_UnlockVram(u16 mask, u16 id);

u32 disableBankForX_(u16 *p) {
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
    OSi_UnlockVram((u16)mask, GXi_VRamLockId);
    return mask;
}

#pragma thumb reset
