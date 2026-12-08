#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
extern UnkStruct_02120228 *data_02120228;
extern u8 data_020fd474[];
extern u8 data_020fd484[][2];
void *func_0208d638(u32 size, int align);
void *func_0208cadc(int a, int b, int c);
void func_0208c9d8(void *obj, int a, int b);
void func_0207c420(int y);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207c47c(void *task);

void func_0207c2f0(int idx) {
    int n = data_020fd474[idx];
    int i;
    data_02120228 = func_0208d638(0x1c, 4);
    data_02120228->x16 = -2;
    data_02120228->x17 = idx;
    for (i = 0; i < n; i++) {
        data_02120228->obj[i] = func_0208cadc(0, data_020fd484[idx][i], 1);
        func_0208c9d8(data_02120228->obj[i], -1, 1);
    }
    data_02120228->x8 = func_0208cadc(0, 1, 1);
    func_0208c9d8(data_02120228->x8, -1, 1);
    func_0207c420(0xc0);
    data_02120228->xc = func_0208e360(0, func_0207c47c, 0, 0x78);
}

#pragma thumb reset
