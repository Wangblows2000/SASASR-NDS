// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x7c]; void (*cb)(s32 *info); } UnkStruct_0211ecf0;
extern UnkStruct_0211ecf0 data_0211ecf0;
BOOL func_0207c14c(s32 *out);

void func_0207c198(void) {
    s32 info[3];
    func_0207c14c(info);
    data_0211ecf0.cb(info);
}

#pragma thumb reset
