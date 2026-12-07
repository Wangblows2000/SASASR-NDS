// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006d1c_Win {
    u8 flag;
    u8 unk1;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} UnkStruct_02006d1c_Win;

extern UnkStruct_02006d1c_Win data_021145e8;
extern u32 data_02103188;
extern u8 data_0210318c[];
void func_020ce454(void *reg, void *param, s32 x1, s32 y1, s32 x2, s32 y2);

void func_02006d1c(void) {
    if (data_021145e8.flag) {
        switch (data_02103188) {
        case 0:
        case 1:
            break;
        case 2:
            func_020ce454((void *)0x04001020, data_0210318c, data_021145e8.x1, data_021145e8.y1, data_021145e8.x2, data_021145e8.y2);
            break;
        case 3:
            func_020ce454((void *)0x04001030, data_0210318c, data_021145e8.x1, data_021145e8.y1, data_021145e8.x2, data_021145e8.y2);
            break;
        }
        data_021145e8.flag = 0;
    }
}

#pragma thumb reset
