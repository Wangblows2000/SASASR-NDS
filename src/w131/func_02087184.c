#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u16 v[4];
} UnkEnt_020fdcc4;

extern UnkStruct_02120334 data_02120334;
extern s8 data_020fdc4b[][4][4];
extern UnkEnt_020fdcc4 data_020fdcc4[][4];
extern UnkEnt_020fdcc4 data_020fdcc8[][4];
extern UnkEnt_020fdcc4 data_020fdcc6[][4];
extern UnkEnt_020fdcc4 data_020fdcca[][4];
s32 func_0207f194(s32 a);
void func_02089254(s32 a);
void func_0207c9d0(s32 a, s32 b, s32 c, s32 d);

void func_02087184(s32 col) {
    s32 cur = data_02120334.f1;
    s32 v = data_020fdc4b[func_0207f194(1)][cur][col];
    if (v == -1) {
        return;
    }
    if (v == 0) {
        data_02120334.f0 = cur;
    }
    if (v == -2) {
        data_02120334.f1 = data_02120334.f0;
    } else {
        data_02120334.f1 = v;
    }
    func_02089254(8);
    func_0207c9d0(data_020fdcc4[func_0207f194(1)][data_02120334.f1].v[0], data_020fdcc8[func_0207f194(1)][data_02120334.f1].v[0],
                  data_020fdcc6[func_0207f194(1)][data_02120334.f1].v[0], data_020fdcca[func_0207f194(1)][data_02120334.f1].v[0]);
}

#pragma thumb reset
