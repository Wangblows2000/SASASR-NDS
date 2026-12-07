#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x31b8 - 0x10];
    u32 f31b8;
    volatile s32 f31bc;
    u32 f31c0;
} UnkStruct_02044088;

u32 func_020756b4(u32 *a, u32 *b);
void func_02075730(void);
void func_02040444(u32 q, s32 type);
u8 *func_0204042c(u32 q, s32 type, s32 size);
void func_02040484(u32 q, u8 *m);

BOOL func_02044088(UnkStruct_02044088 *o)
{
    u32 a;
    u32 b;
    u32 r = func_020756b4(&a, &b);
    if (b != 0 && (o->f31bc == 0 || o->f31bc == 1)) {
        if (b == 1) {
            func_02040444(o->fc, 5);
        } else {
            u8 *m = func_0204042c(o->fc, 13, 8);
            *(u32 *)(m + 0xc) = a;
            *(u32 *)(m + 0x10) = b;
            func_02040484(o->fc, m);
        }
        o->f31b8 = r;
        o->f31bc = b;
        o->f31c0 = b;
    }
    func_02075730();
    if (o->f31bc != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
