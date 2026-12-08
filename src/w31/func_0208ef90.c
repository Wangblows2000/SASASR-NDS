#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 *unk8;
} UnkStruct_0208ef90;
BOOL func_02075744(void);
u32 *func_0208f468(u32 *);
extern s32 data_02120414;

s32 func_0208ef90(UnkStruct_0208ef90 *out) {
    u32 n;
    u32 *p;
    if (func_02075744()) {
        return 1;
    }
    if (data_02120414 != 4) {
        return 0x11;
    }
    p = func_0208f468(&n);
    if (n == 0) {
        return 0x12;
    }
    out->unk0 = n;
    out->unk4 = *p;
    out->unk8 = p + 1;
    return 0;
}

#pragma thumb reset
