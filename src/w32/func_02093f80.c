#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkCb_02093f80)(s32, s32, s32, s32, s32, u32);

typedef struct {
    u8 pad[0x14];
    u8 unk14;
    u8 pad15[0x680 - 0x15];
    void *unk680;
    u8 pad684[0x770 - 0x684];
    UnkCb_02093f80 cb;
    u32 cbArg;
} UnkStruct_020996c0;

UnkStruct_020996c0 *func_020996c0(void);
void func_020972ac(void);
void func_02075758(s32 a, s32 b);
void func_02094480(s32 a);
s32 func_0208fd44(void *p);
void func_020948a8(void);

void func_02093f80(s32 a, s32 b) {
    s32 flag;
    UnkStruct_020996c0 *ctx;
    BOOL two;
    s32 r;
    if (func_020996c0() == NULL || a == 0) {
        return;
    }
    func_020972ac();
    func_02075758(a, b);
    flag = 1;
    func_02094480(1);
    if (func_020996c0()->unk680 != NULL) {
        flag = 0;
    }
    ctx = func_020996c0();
    two = func_020996c0()->unk14 == 2;
    r = func_0208fd44(func_020996c0()->unk680);
    ctx->cb(a, 0, flag, two, r, func_020996c0()->cbArg);
    func_020948a8();
}

#pragma thumb reset
