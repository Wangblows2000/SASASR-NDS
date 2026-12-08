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
void *func_0208c84c(void *obj, int a);
void func_0208ca74(int a, int b, void *c);
void func_0208c9d8(void *obj, int a, int b);
void func_0207c420(int y);
void func_0208e3c8(int a, void *task);

void func_0207c66c(void *task) {
    data_02120228->x14++;
    if (data_02120228->x14 >= 0x10) {
        int n = data_020fd474[data_02120228->x17];
        int i;
        for (i = 0; i < n; i++) {
            int c = data_020fd484[data_02120228->x17][i];
            func_0208ca74(0, c, func_0208c84c(data_02120228->obj[i], 0));
            func_0208c9d8(data_02120228->obj[i], -1, 1);
        }
        func_0207c420(0xa8);
        data_02120228->x14 = 0;
        data_02120228->x16 = -1;
        if (data_02120228->x10 != NULL) {
            data_02120228->x10 = NULL;
            func_0208e3c8(0, task);
        }
    }
}

#pragma thumb reset
