#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0210a51c {
    u8 pad0[0xc];
    s32 fc;
} UnkStruct_0210a51c;

extern UnkStruct_0210a51c data_0210a51c;
s32 func_0205ec2c(void *a, void *b, s32 c, s32 d, void *e);

s32 func_0205ee38(void *a, void *b) {
    u8 buf[0xc];
    return func_0205ec2c(a, b, data_0210a51c.fc, 0, buf);
}

#pragma thumb reset
