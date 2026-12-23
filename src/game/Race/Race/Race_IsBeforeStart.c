#include <nitro/types.h>

typedef struct {
    u8 pad0[0x77c];
    s32 f77c;
} UnkStruct_0203036c;

#pragma thumb on

BOOL Race_IsBeforeStart(UnkStruct_0203036c *p)
{
    switch (p->f77c) {
    case 0:
    case 1:
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
