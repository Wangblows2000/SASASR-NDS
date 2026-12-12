#include <nitro/types.h>
#include <w62/w62.h>
#include <w62/rect.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02086f14;

typedef struct {
    u8 v[8];
} UnkHit_02086f14;

extern UnkStruct_02086f14 data_02120334;
extern UnkHit_02086f14 data_020fdc84[][4];

BOOL func_0208d9e8(UnkHit_02086f14 *r);
void func_0207c3bc(s32 a);
BOOL func_0208d8f8(s32 a);
BOOL func_0208d928(s32 a);
void func_02087184(s32 a);

void func_02086f14(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (func_0208d9e8(&data_020fdc84[func_0207f194(1)][i])) {
            func_0207c3bc(1);
            data_02120334.f1 = i;
            func_0207c9d0(data_020fdcc4[func_0207f194(1)][data_02120334.f1].v,
                          data_020fdcc8[func_0207f194(1)][data_02120334.f1].v,
                          data_020fdcc6[func_0207f194(1)][data_02120334.f1].v,
                          data_020fdcca[func_0207f194(1)][data_02120334.f1].v);
            return;
        }
    }
    if (func_0208d8f8(1)) {
        func_0207c3bc(1);
        return;
    }
    if (func_0208d8f8(2)) {
        func_0207c3bc(0);
        return;
    }
    if (func_0208d928(0x40)) {
        func_02087184(1);
        return;
    }
    if (func_0208d928(0x80)) {
        func_02087184(3);
        return;
    }
    if (func_0208d928(0x20)) {
        func_02087184(0);
        return;
    }
    if (func_0208d928(0x10)) {
        func_02087184(2);
    }
}

#pragma thumb reset
