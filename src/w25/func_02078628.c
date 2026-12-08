// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
} UnkStruct_0211eca0;

extern UnkStruct_0211eca0 data_0211eca0;

s32 func_020b50a8(u32 a, u32 b, u32 c);
s32 func_020b527c(void);
s32 func_020b4fc0(u32 a, void (*cb)(void *));
void func_02078370(void *arg);

BOOL func_02078628(void) {
    switch (data_0211eca0.f18) {
    case 5:
        if (func_020b50a8(0, 0, 0) != 3) {
            return FALSE;
        }
        break;
    case 7:
        if (func_020b527c() != 3) {
            return FALSE;
        }
        break;
    case 1:
        if (func_020b4fc0(data_0211eca0.f8, func_02078370) != 3) {
            return FALSE;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
