#include <nitro/types.h>

#pragma thumb on

extern void G3X_SetFog(void *p, s32 a, s32 n);

void Display_SetFog(void *self, void *p, u32 color, s32 unused, s32 n) {
    if (n < 0) n = 0;
    if (n > 10) n = 10;
    G3X_SetFog(p, 0, n);
    *(vu32 *)0x04000358 = color | 0x1f0000;
}

#pragma thumb reset
