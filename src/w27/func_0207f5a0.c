#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x20];
    s32 f20;
    s32 f24;
    u8 rest[0xe8 - 0x28];
} UnkInfo_0207f5a0;

extern s32 *data_021202b4;
s32 func_0207c184(UnkInfo_0207f5a0 *info);
void func_020d86f4(void);

s32 func_0207f5a0(void) {
    UnkInfo_0207f5a0 info;
    switch (*data_021202b4) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (func_0207c184(&info) != 1) {
            func_020d86f4();
        }
        if (info.f20 >= 0 && info.f20 <= 3 && info.f24 == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}

#pragma thumb reset
