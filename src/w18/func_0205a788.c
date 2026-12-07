#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x820c];
    u8 f820c[4];
    u32 f8210;
    u8 pad8214[0x821c - 0x8214];
    u32 f821c;
} UnkStruct_0205a788;

BOOL func_020599a4(UnkStruct_0205a788 *p);
u32 func_020c8398(void *p);
void func_020c8350(void *p, u32 a);

s32 func_0205a788(UnkStruct_0205a788 *p) {
    if (func_020599a4(p)) {
        return 1;
    }
    p->f821c = func_020c8398(p->f820c);
    func_020c8350(p->f820c, 0);
    p->f8210 = 1;
    return 0;
}

#pragma thumb reset
