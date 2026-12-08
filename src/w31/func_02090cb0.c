#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void func_02071b48(void);
BOOL func_02071bc0(void);
BOOL func_02071bcc(void);
void func_02071be4(u8 *, u8 *);
void func_02071c1c(void);
BOOL func_020751bc(u32);
void func_02090b90(void *, s32);
u64 func_02071c24(void);
void func_02074d64(u8 *, u64);
s32 func_02071bd8(void);
void func_020909c0(s32, s32);
void func_02090a80(void);

void func_02090cb0(void) {
    s32 n;
    func_02071b48();
    if (!func_02071bc0()) {
        return;
    }
    if (func_02071bcc()) {
        func_02071be4(data_02120450->unk48, data_02120450->unk148);
        func_02071c1c();
        if (func_020751bc(data_02120450->unk1C)) {
            func_02090b90(func_02090a80, 2);
            return;
        }
        func_02074d64(data_02120450->unk3C, func_02071c24());
        func_02090b90(func_02090a80, 3);
        return;
    }
    n = func_02071bd8();
    if (n <= -29000) {
        func_020909c0(9, n);
        return;
    }
    func_020909c0(2, n);
}

#pragma thumb reset
