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
} UnkStruct_02086d18;

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkCtx_02086d18;

extern UnkStruct_02086d18 data_02120334;
extern s8 data_020fdc44[];

UnkCtx_02086d18 *func_0208897c(void);
s32 func_0207f178(void);
void func_02086de8(void);
void func_0207cb20(void);
void func_0207c818(s32 a);
void func_02086e80(void);

void func_02086d18(void) {
    UnkCtx_02086d18 *p = func_0208897c();

    data_02120334.f2 = 0;
    if (data_02120334.f0 == 0) {
        data_02120334.f0 = 1;
    }
    if (func_0207f178()) {
        if (data_02120334.f1 == 2) {
            data_02120334.f1 = 0;
        }
        if (data_02120334.f0 == 2) {
            data_02120334.f0 = 1;
        }
    }
    func_02086de8();
    func_0207cb20();
    func_0207c708(0x32, data_020fdc44[func_0207f178()], p->ff4 + 1);
    func_0207c818(1);
    func_0207c9d0(data_020fdcc4[func_0207f194(1)][data_02120334.f1].v,
                  data_020fdcc8[func_0207f194(1)][data_02120334.f1].v,
                  data_020fdcc6[func_0207f194(1)][data_02120334.f1].v,
                  data_020fdcca[func_0207f194(1)][data_02120334.f1].v);
    func_0207f11c(func_02086e80);
}

#pragma thumb reset
