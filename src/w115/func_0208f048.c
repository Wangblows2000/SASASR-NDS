#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
} UnkStruct_02120414;
BOOL func_02075744(void);
s32 func_0208f470(u32, u32, u32, u32, u32, u32);
BOOL func_0208f3e8(s32);
extern UnkStruct_02120414 data_02120414;

s32 func_0208f048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (func_02075744()) {
        return 1;
    }
    if (data_02120414.state != 1 && data_02120414.state != 4) {
        return 7;
    }
    if (a0 > 1000 || a4 > 764) {
        return 2;
    }
    if (a3 == 0 && a4 != 0) {
        return 2;
    }
    switch (func_0208f470(a0, data_02120414.unk4, a1, a2, a3, a4)) {
    case 3:
        return 8;
    case 2:
        return 9;
    }
    data_02120414.state = 2;
    func_0208f3e8(-1);
    return 0;
}

#pragma thumb reset
