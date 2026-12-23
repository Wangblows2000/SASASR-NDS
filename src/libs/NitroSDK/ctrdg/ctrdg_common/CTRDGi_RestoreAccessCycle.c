#include <nitro/types.h>

typedef struct {
    u32 speed;
    u32 phi;
} UnkSave_020e004c;

#pragma thumb on
void CTRDGi_RestoreAccessCycle(volatile UnkSave_020e004c *p) {
    u32 v;

    v = p->speed;
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0xc) | (v << 2));
    v = p->phi;
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0x10) | (v << 4));
}
#pragma thumb reset
