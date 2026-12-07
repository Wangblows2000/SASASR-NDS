#include <nitro/types.h>
#pragma thumb on
void func_020208e0(u32, s32, s32, s32);
void func_0202b428(u32, s32, s32);
typedef struct { u8 pad[8]; u32 f8; } UnkStruct_02022974;
s32 func_02022974(UnkStruct_02022974 *p, u32 a) {
    u32 f = p->f8;
    if (a == f) {
        s32 v = *(s32 *)(f + 0x7d0) - 10;
        if (v < 0) v = 0;
        func_020208e0(f + 0x7b4, 6, v, 1);
        if (v == 0) {
            func_0202b428(p->f8, 1, 0);
        }
    }
    return 0;
}
#pragma thumb reset
