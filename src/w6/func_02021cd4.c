#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_02021cd4;

void func_0205e118(u32, s32, s32);
void func_020213dc(UnkStruct_02021cd4 *);
void func_020208e0(void *, s32, s32, s32);

void func_02021cd4(UnkStruct_02021cd4 *p) {
    func_0205e118(0xc1489c3f, 0, 0);
    func_020213dc(p);
    func_020208e0(p->f8 + 0x7b4, 6, 0, 1);
}

#pragma thumb reset
