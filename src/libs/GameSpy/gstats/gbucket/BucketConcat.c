/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DoFind();
s32 DoGet();
s32 strlen();
s32 gsimalloc();
s32 strcpy();
s32 strcat();
s32 DoSet();
s32 gsifree();

s32 BucketConcat(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DoFind();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DoGet(t0);
    s32 t2 = strlen();
    s32 t3 = strlen(p2);
    s32 t4 = gsimalloc(((t2 + t3) + 0x1));
    strcpy(t4, t1);
    strcat(t4, p2);
    DoSet(t0, t4);
    gsifree(t4);
    s32 t5 = DoGet(t0);
    return t5;
}

#pragma thumb reset
