#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_02040d84;

u32 func_020d83fc(void);
void func_020d8410(u32);
void func_020d5208(const void *, void *, u32);

s32 func_02040d84(UnkStruct_02040d84 *p, u32 ch) {
    UnkStruct_02040d84 c;
    u32 e = func_020d83fc();
    u16 bit = 1 << ch;
    s32 ret = 1;
    if (!(p->f2 & bit)) {
        func_020d8410(e);
        return 0;
    }
    func_020d5208(p, &c, sizeof(c));
    func_020d8410(e);
    if (c.f4 & bit) {
        return 2;
    }
    if (c.f6 & bit) {
        return 3;
    }
    if (c.f8 & bit) {
        return 4;
    }
    if (c.fa & bit) {
        return 5;
    }
    if (c.fc & bit) {
        ret = 6;
    }
    return ret;
}

#pragma thumb reset
