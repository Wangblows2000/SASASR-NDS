#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0x50]; s32 active; } UnkStruct_02121dd8;
extern UnkStruct_02121dd8 data_02121dd8;
extern u32 data_0211373c[];
void func_020b974c(s32 a);
void func_020d6ec8(s32 ms);
s32 func_020b96c8(s32 a);

s32 func_020b97f0(s32 a) {
    u32 i;
    u32 j;
    s32 r;
    for (i = 0; i < 6; i++) {
        func_020b974c(a);
        for (j = 0; j < data_0211373c[i] / 100; j++) {
            if (data_02121dd8.active == 0) return 0;
            func_020d6ec8(100);
            r = func_020b96c8(a);
            if (r != 0) return r;
        }
    }
    return 0;
}

#pragma thumb reset
