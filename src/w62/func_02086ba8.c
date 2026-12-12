#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];
    void *f10[3];
} UnkWork_02086ba8;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_02086ba8 *f4;
} UnkStruct_02086ba8;

typedef struct {
    u16 v;
    u16 pad;
} UnkPos_02086ba8;

extern UnkStruct_02086ba8 data_0212032c;
extern UnkPos_02086ba8 data_020fdb98[];
extern UnkPos_02086ba8 data_020fdb9a[];

s32 func_0208a074(void);
void func_02089254(s32 se);
void func_02088fd8(s32 a);
s32 func_0208c84c(void *p, s32 a);
void func_0208ca74(s32 a, s32 b, s32 c);
void func_0208c940(void *p, s32 a, s32 x, s32 y);
void func_0208c9d8(void *p, s32 a, s32 b);
void func_0208c7f0(void *p);
void func_0208a04c(void);
void func_02086c80(void);

void func_02086ba8(void) {
    s32 idx = data_0212032c.f0 - 4;

    switch (func_0208a074()) {
    case 1:
        func_02089254(0xe);
        func_02088fd8(idx);
        func_0208ca74(0, 0x56, func_0208c84c(data_0212032c.f4->f4[idx], 0));
        func_0208c940(data_0212032c.f4->f4[idx], -1, data_020fdb98[idx].v, data_020fdb9a[idx].v);
        func_0208c9d8(data_0212032c.f4->f4[idx], -1, 3);
        func_0208c7f0(data_0212032c.f4->f10[idx]);
        data_0212032c.f4->f10[idx] = NULL;
        break;
    case 0:
        func_02089254(7);
        func_0208ca74(0, 0x11, func_0208c84c(data_0212032c.f4->f10[idx], 0));
        func_0208c940(data_0212032c.f4->f10[idx], -1, data_020fdb98[(u32)(idx + 3)].v, data_020fdb9a[(u32)(idx + 3)].v);
        func_0208c9d8(data_0212032c.f4->f10[idx], -1, 3);
        break;
    default:
        return;
    }
    func_0208a04c();
    func_0207f11c(func_02086c80);
}

#pragma thumb reset
