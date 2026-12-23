#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} Sub_0202aacc;

typedef struct {
    u8 pad0[0x764];
    Sub_0202aacc *f764;
    u8 pad768[0x89c - 0x768];
    s32 f89c;
    u8 pad8a0[0x958 - 0x8a0];
    s32 f958;
} UnkStruct_0202aacc;

#pragma thumb on

BOOL Racer_IsInvulnerable(UnkStruct_0202aacc *p)
{
    BOOL t;
    if (p->f958 > 0)
        return TRUE;
    t = TRUE;
    if (p->f764->f114 != 0 && p->f764->f114 != 3)
        t = FALSE;
    if (!t)
        return TRUE;
    if (p->f89c > 0)
        return TRUE;
    return FALSE;
}

#pragma thumb reset
