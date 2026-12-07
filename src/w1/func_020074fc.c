// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020074fc {
    u8 unk0[0x11d];
    u8 unk11D;
} UnkStruct_020074fc;

extern UnkStruct_020074fc *data_027e0064;
extern u8 data_02118c0c[];
void func_02064ae4(void *a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, u32 h);
void func_02064aa0(void *a, u32 b, u32 c, u32 d);

void func_020074fc(void) {
    if (data_027e0064->unk11D == 2) {
        func_02064ae4(data_02118c0c, 0xcbcd81d2, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        func_02064aa0(data_02118c0c, 0x89d577e9, 0x5e391a57, 1);
    } else {
        func_02064ae4(data_02118c0c, 0x89d577e9, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        func_02064aa0(data_02118c0c, 0xcbcd81d2, 0x5e391a57, 1);
    }
}

#pragma thumb reset
