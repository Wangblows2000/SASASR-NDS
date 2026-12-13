// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x38]; s32 x38; u8 pad1[0x78 - 0x3c]; s32 x78; } UnkStruct_0211ecf0;
typedef struct { u8 pad0[0xc]; s32 xc; } UnkStruct_0210d514;
extern UnkStruct_0211ecf0 data_0211ecf0;
extern UnkStruct_0210d514 data_0210d514;
u32 func_0207bf18(void);

BOOL func_0207c14c(s32 *out) {
    out[0] = data_0211ecf0.x38;
    if (data_0210d514.xc == -1) {
        out[1] = -1;
    } else {
        out[1] = data_0210d514.xc - func_0207bf18();
    }
    out[2] = data_0211ecf0.x78;
    return TRUE;
}

#pragma thumb reset
