#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0x1300];
    s32 mode;
    u8 pad1304[4];
    u8 f1308;
    u8 pad1309[0xb];
    u32 f1314;
    u8 pad1318[0x18];
    s32 f1330;
    u8 f1334[4];
    u32 f1338[3];
} UnkStruct_0204f168;
typedef struct { u8 pad[0x174]; u8 f174[4]; } UnkG_0204f168;
extern UnkG_0204f168 *data_027e0064;
BOOL func_02014d84(void *, u32);
void func_0204e62c(UnkStruct_0204f168 *, u32, u32);
void func_0204e688(UnkStruct_0204f168 *, u32, u32, u32, s32);
BOOL func_0204f168(UnkStruct_0204f168 *o, s32 idx, s32 force) {
    if (o->f1330 != 0) {
        return FALSE;
    }
    if (idx >= 3) {
        return FALSE;
    }
    if (idx != o->mode || force == 1) {
    o->mode = idx;
    o->f1334[idx] = 0;
    if (o->mode == 2 && func_02014d84(data_027e0064->f174, o->f1308)) {
        func_0204e62c(o, o->f1308, o->f1314);
    } else {
        func_0204e688(o, o->f1308, o->f1314, o->f1338[o->mode], 6);
    }
    return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
