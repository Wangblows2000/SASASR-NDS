#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c1dc[];
extern u8 data_0210c204[];
extern u8 data_0210c228[];
void func_02071114(void *p);

BOOL func_02071a84(s32 m) {
    switch (m) {
    case 0:
        func_02071114(data_0210c1dc);
        break;
    case 2:
        func_02071114(data_0210c204);
        break;
    case 1:
        func_02071114(data_0210c228);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
