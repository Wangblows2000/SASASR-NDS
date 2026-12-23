#include <nitro/types.h>
#pragma thumb on
u32 FSi_EmptyArchiveProc(void *o, s32 a) {
    u32 r; if (a == 1) r = 4; else r = 0x102; return r;
}
#pragma thumb reset
