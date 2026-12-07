#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} UnkStr_0204fc90;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_0204fc90;

extern void *data_02118478;
extern u8 data_0210afd8[];
BOOL func_0204acb4(void *, UnkStr_0204fc90 *);
void func_0206c61c(void *, void *);
void func_0206c650(void *, s32);
void func_0206c784(UnkStr_0204fc90 *);

#pragma thumb on
void func_0204fc90(u8 *a, UnkReq_0204fc90 *o)
{
    UnkStr_0204fc90 s;
    s.a = 0;
    s.b = 0;
    if (func_0204acb4(data_02118478, &s)) {
        func_0206c61c(o->f14, &s);
    } else if (o->f10 > 0 && *o->fc == 1) {
        *(s32 *)(a + 0x24) = 2;
        func_0206c650(o->f14, 0);
    } else {
        func_0206c61c(o->f14, data_0210afd8);
    }
    func_0206c784(&s);
}
#pragma thumb reset
