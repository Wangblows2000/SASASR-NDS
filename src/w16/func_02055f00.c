#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct UnkInfo_02055f00 {
    u8 pad0[0x20];
    u8 b20;
} UnkInfo_02055f00;

extern u8 data_02118c0c[];
void func_02064de0(void *p, s32 a, UnkInfo_02055f00 *info);
BOOL func_02037420(s32 a, s32 b, UnkInfo_02055f00 *info);
void func_0206c650(void *p, s32 v);

static inline BOOL Check_02055f00(UnkStruct_w15arg *p1, UnkInfo_02055f00 *info) {
    if (func_02037420(p1->val[0], p1->val[1], info) && info->b20 == 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void func_02055f00(s32 p0, UnkStruct_w15arg *p1) {
    UnkInfo_02055f00 info;
    func_02064de0(data_02118c0c, p1->val[2], &info);
    func_0206c650(p1->f14, Check_02055f00(p1, &info));
}

#pragma thumb reset
