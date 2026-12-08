// data: 0x0210c0c4-0x0210c0e0
#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

typedef struct {
    char *name;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
} UnkStruct_0210c0c4;

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_02129724;

extern char data_0210c0c0[];
UnkStruct_0210c0c4 data_0210c0c4 = { data_0210c0c0, 0, 0x1000, 0, 0, 0, 20000 };
extern char data_0210c0e0[];
extern u8 data_0211bf90[];
extern UnkStruct_02129724 data_02129724;
s32 func_020e3870(const char *a, const char *b);
BOOL func_02072094(u32 h, u32 p);
void func_02073dec(void *p);
u32 func_020718f0(u32 h, void *a, void *b);
BOOL func_0207215c(u32 h);
s32 func_020d6ec4(u32 v);
void func_020721c8(u32 h, s32 v);

static inline void setup(void) {
    u8 *c;
    if (func_020e3870(data_0210c0c4.name, data_0210c0e0)) {
        data_0210c0c4.f14 = 1;
    }
    c = W24_CTX;
    data_0210c0c4.fc = W24_U32(c, 0x120c);
    data_0210c0c4.f10 = W24_U32(c, 0x1210);
}

s32 func_020713a4(s32 mode) {
    u8 *c;
    setup();
    if (func_02072094(W24_U32(W24_CTX, 0x1314), (u32)&data_0210c0c4)) {
        return 4;
    }
    if (mode == 1) {
        func_02073dec(data_0211bf90);
    }
    c = W24_CTX;
    W24_U32(W24_CTX, 0x1004) = func_020718f0(W24_U32(c, 0x1314), c + 0x1200, c + 0x11cc);
    if (W24_U32(W24_CTX, 0x1004) != 0) {
        return 4;
    }
    if (func_0207215c(W24_U32(W24_CTX, 0x1314))) {
        return 4;
    }
    func_020721c8(W24_U32(W24_CTX, 0x1314), func_020d6ec4(data_02129724.f4) - 1);
    return 0;
}

#pragma thumb reset
