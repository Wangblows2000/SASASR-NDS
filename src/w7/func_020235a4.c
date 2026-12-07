#include <nitro/types.h>
#pragma thumb on
extern void *data_021145fc;
void func_02020900(u32, s32, s32);
void func_0200c45c(void *, s32, s32);
typedef struct { u8 pad[8]; u32 f8; u8 padc[0x218 - 0xc]; s32 f218; s32 f21c; } UnkStruct_020235a4;
void func_020235a4(UnkStruct_020235a4 *p, s32 a, u8 *b) {
    p->f218--;
    if (*(u32 *)(b + 0x50) == p->f8) {
        p->f21c++;
        func_02020900(p->f8 + 0x7b4, 6, 10);
        func_0200c45c(data_021145fc, 10, 1);
    }
}
#pragma thumb reset
