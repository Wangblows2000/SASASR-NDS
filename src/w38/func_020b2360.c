#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0xc];
    u8 f14[0xc];
    s32 f20;
    u32 pad24;
    u32 f28;
    u8 pad2c[0x14];
    u32 f40;
    u32 f44;
    u32 f48;
} UnkStruct_020b2360;

extern s32 data_02120e60;
void func_0209c190(void);
s32 func_0209bd00(s32 domain, s32 type, s32 proto);
void func_020b21b8(void *list);

void func_020b2360(UnkStruct_020b2360 *c, u32 a, u32 b, s32 flag, u32 e, u32 f) {
    if (flag == 0 && data_02120e60 != 1) {
        return;
    }
    func_0209c190();
    c->f44 = e;
    c->f0 = b;
    c->f48 = f;
    c->f4 = a;
    c->f40 = 0;
    c->f28 = 0;
    c->f20 = func_0209bd00(2, 2, 0);
    func_020b21b8(c->f14);
    func_020b21b8(c->f8);
}

#pragma thumb reset
