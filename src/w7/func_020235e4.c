#include <nitro/types.h>
#pragma thumb on
void func_0205e118(u32, s32, s32);
void func_020213dc(void *);
void func_020208e0(u32, s32, s32, s32);
typedef struct { u8 pad[8]; u32 f8; } UnkStruct_020235e4;
void func_020235e4(UnkStruct_020235e4 *p) {
    func_0205e118(0xc1489c3f, 0, 0);
    func_020213dc(p);
    func_020208e0(p->f8 + 0x7b4, 6, 0, 1);
}
#pragma thumb reset
