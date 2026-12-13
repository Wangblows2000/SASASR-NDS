#include <nitro/types.h>

typedef struct {
    u8 pad0[0xaa8];
    s32 faa8;
    s32 faac;
} UnkStruct_02029940;

extern void *data_027e018c;
BOOL func_02042fb8(void *mgr);

#pragma thumb on

s32 func_02029940(UnkStruct_02029940 *p, s32 a)
{
    if (func_02042fb8(data_027e018c) == 0) {
        p->faa8 += a;
    } else {
        p->faac += a;
        p->faa8 += a;
    }
    return p->faa8;
}

#pragma thumb reset
