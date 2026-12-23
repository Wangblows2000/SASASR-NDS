/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 gsimalloc();
s32 strcpy();

s32 goastrdup(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = strlen(p0);
    s32 t1 = gsimalloc((t0 + 0x1));
    if (t1 != 0) {
        strcpy(t1, p0);
    }
    return t1;
}

#pragma thumb reset
