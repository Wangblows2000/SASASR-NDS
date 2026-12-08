#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u16 f4;
    u16 pad6;
    u32 f8;
    u16 fc;
    u16 pade;
    u32 f10;
    u8 f14;
    u8 f15;
    u16 pad16;
    void *f18;
    u32 f1c;
    u32 pad20;
    u32 f24;
    u32 pad28;
} UnkStruct_020b2ddc;

void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
void *func_0209b104(s32 a, s32 b, s32 c, void *hash, void *cmp, void *free);
void func_020b2db4(void);
void func_020b2dc0(void);
void func_020b2d9c(void);

UnkStruct_020b2ddc *func_020b2ddc(void *unused, u32 a, u16 b) {
    UnkStruct_020b2ddc *p = func_0209c67c(sizeof(UnkStruct_020b2ddc));
    if (p == 0) {
        return 0;
    }
    p->f18 = func_0209b104(8, 8, 4, func_020b2db4, func_020b2dc0, func_020b2d9c);
    if (p->f18 == 0) {
        func_0209c69c(p);
        return 0;
    }
    p->f14 = 0;
    p->f15 = 0;
    p->f24 = 0;
    p->f1c = 0;
    p->f10 = 0;
    p->f0 = a;
    p->f4 = b;
    p->f8 = 0;
    p->fc = 0;
    return p;
}

#pragma thumb reset
