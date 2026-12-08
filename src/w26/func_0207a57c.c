// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x38]; s32 x38; u8 pad1[0x78 - 0x3c]; s32 x78; } UnkStruct_0211ecf0;
typedef struct { u8 pad0[0xc]; s32 xc; } UnkStruct_0210d514;
extern UnkStruct_0211ecf0 data_0211ecf0;
extern UnkStruct_0210d514 data_0210d514;
s32 func_0207a198(void);
void func_0207935c(void);
void func_0207c198(void);

void func_0207a57c(void) {
    s32 r = func_0207a198();
    data_0211ecf0.x78 = r;
    func_0207935c();
    if (r == 1) {
        data_0211ecf0.x38 = 6;
    } else {
        data_0211ecf0.x38 = 7;
    }
    data_0210d514.xc = -1;
    func_0207c198();
}

#pragma thumb reset
