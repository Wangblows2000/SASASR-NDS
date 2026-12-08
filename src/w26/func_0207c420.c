#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];   /* 0x00 */
    void *x8;       /* 0x08 */
    void *xc;       /* 0x0c */
    void *x10;      /* 0x10 */
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
typedef struct { u16 x0; u16 x2; } UnkStruct_020fd47c;

extern UnkStruct_02120228 *data_02120228;
extern u8 data_020fd474[];
extern u8 data_020fd492[][2];
extern UnkStruct_020fd47c data_020fd47c[];
void func_0208c940(void *obj, int a, int b, int y);

void func_0207c420(int y) {
    int n = data_020fd474[data_02120228->x17];
    int i;
    func_0208c940(data_02120228->x8, -1, 0, y);
    for (i = 0; i < n; i++) {
        func_0208c940(data_02120228->obj[i], -1, data_020fd47c[data_020fd492[data_02120228->x17][i]].x0, y + 4);
    }
}

#pragma thumb reset
