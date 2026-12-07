#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u8 pad4[0x810 - 4];
    u32 f810;
    u32 f814;
    u32 f818[4];
    u32 f828[4];
    u8 f838[4];
    u8 pad83c[0x8d0 - 0x83c];
    u32 f8d0;
} UnkStruct_0205aa14;

extern u8 data_02109e28[];

void func_02059018(UnkStruct_0205aa14 *p);

UnkStruct_0205aa14 *func_0205aa14(UnkStruct_0205aa14 *p) {
    s32 i;
    func_02059018(p);
    p->vtbl = data_02109e28;
    p->f810 = 0;
    p->f814 = 0;
    p->f8d0 = 0;
    for (i = 0; i < 4; i++) {
        p->f818[i] = 0;
        p->f828[i] = 0;
        p->f838[i] = 0;
    }
    return p;
}

#pragma thumb reset
