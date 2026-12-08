#include <nitro/types.h>

#pragma thumb on

extern u8 *data_0211dcf0;
BOOL func_020d6d1c(void *p);
u32 func_0206ef0c(void);
BOOL func_02073c1c(void);
void func_02075758(s32 a, s32 b);
void func_02072610(u8 *o);
void func_020758ec(u32 a, void *p, u32 c);

s32 func_02073b60(void) {
    s32 ret;
    u32 v;
    if (data_0211dcf0 == NULL || *(u32 *)(data_0211dcf0 + 0x1be0) == 0) {
        return 0;
    }
    if (func_020d6d1c(data_0211dcf0 + 0x1b74) == 1) {
        v = func_0206ef0c();
        if (v == 0xff || v > 99) {
            v = 99;
        }
        switch (*(u32 *)(data_0211dcf0 + 0x1020)) {
        case 8:
            if (func_02073c1c() == 0) {
                ret = 3;
                break;
            }
            ret = 2;
            break;
        case 2:
            func_02075758(8, -52100 - (s32)v);
            ret = 3;
            break;
        case 3:
        case 4:
        case 6:
            func_02075758(0x12, -33010);
            ret = 3;
            break;
        default:
            func_02075758(0x12, -33030);
            ret = 3;
            break;
        }
    } else {
        return 1;
    }
    func_02072610(data_0211dcf0);
    func_020758ec(0, data_0211dcf0, 0);
    data_0211dcf0 = NULL;
    return ret;
}

#pragma thumb reset
