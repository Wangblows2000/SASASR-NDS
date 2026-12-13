#include <nitro/types.h>

#pragma thumb on

typedef void (*Cb_020b5b70)(u32 a, u32 b, u32 c, u32 d);

typedef struct {
    u8 pad[0x28];
    Cb_020b5b70 cb;
} UnkStruct_020b5b70;

extern UnkStruct_020b5b70 data_02121b84;

void func_020b5b70(u32 a, u32 b, u32 c, u32 d) {
    Cb_020b5b70 cb = data_02121b84.cb;
    if (cb != 0) {
        cb(a, b, c, d);
    }
}

#pragma thumb reset
