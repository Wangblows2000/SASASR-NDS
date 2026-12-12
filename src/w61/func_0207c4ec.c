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
    u8 x18;
} UnkStruct_02120228;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_020fd47c;

extern UnkStruct_02120228 *data_02120228;
extern u8 data_020fd474[];
extern UnkPos_020fd47c data_020fd47c[];
extern u8 data_020fd492[][2];
extern u8 data_020fd470[];
extern u8 data_020fd484[][2];
extern UnkPos_020fd47c data_020fd47e[];

void func_0208d320(UnkPos_020fd47c *pos, u8 *size, s16 *rect);
BOOL func_0208d9e8(s16 *rect);
void *func_0208c84c(void *obj, int a);
void func_0208ca74(int a, int b, void *c);
void func_0208c940(void *obj, int a, int x, int y);
void func_0208c9d8(void *obj, int a, int b);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207c66c(void *task);

void func_0207c4ec(void) {
    s16 rect[4];
    s32 n = data_020fd474[data_02120228->x17];
    s32 i;
    s32 pal;

    if (data_02120228->x18 == 0) {
        if (data_02120228->x16 != -1) {
            return;
        }
        for (i = 0; i < n; i++) {
            func_0208d320(&data_020fd47c[data_020fd492[data_02120228->x17][i]], data_020fd470, rect);
            if (func_0208d9e8(rect)) {
                if (data_02120228->x10 != NULL) {
                    break;
                }
                pal = data_020fd484[data_02120228->x17][i];
                func_0208ca74(0, pal + 1, func_0208c84c(data_02120228->obj[i], 0));
                func_0208c940(data_02120228->obj[i], -1,
                              data_020fd47c[data_020fd492[data_02120228->x17][i]].x,
                              data_020fd47e[data_020fd492[data_02120228->x17][i]].x);
                func_0208c9d8(data_02120228->obj[i], -1, 1);
                data_02120228->x10 = func_0208e360(0, func_0207c66c, 0, 0x6e);
                data_02120228->x16 = i;
                return;
            }
        }
    }
    data_02120228->x16 = -1;
}

#pragma thumb reset
