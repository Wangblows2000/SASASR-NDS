#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
} UnkStruct_02120414;
typedef struct {
    u8 pad[0x1c];
    u32 unk1C;
} UnkStruct_0208efd8;
BOOL func_02075744(void);
BOOL func_020751f8(UnkStruct_0208efd8 *);
BOOL func_0207527c(UnkStruct_0208efd8 *);
s32 func_02071a38(void);
void func_0208f43c(BOOL, u32);
extern UnkStruct_02120414 data_02120414;

s32 func_0208efd8(u32 a0, UnkStruct_0208efd8 *a1) {
    if (func_02075744()) {
        return 1;
    }
    if (data_02120414.state != 0) {
        return 3;
    }
    if (!func_020751f8(a1) || !func_0207527c(a1)) {
        return 6;
    }
    data_02120414.unk4 = a1->unk1C;
    func_0208f43c(func_02071a38() == 1 ? TRUE : FALSE, a0);
    data_02120414.state = 1;
    return 0;
}

#pragma thumb reset
