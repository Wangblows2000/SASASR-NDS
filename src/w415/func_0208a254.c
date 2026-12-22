#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    void *f8[5];
    u8 f1c;
} UnkStruct_0208a254;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0208a254;

typedef struct {
    u16 v;
    u16 pad;
} UnkVal_0208a254;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect_0208a254;

extern UnkStruct_0208a254 *data_02120378;
extern UnkPos_0208a254 data_020fde6a[];
extern u8 data_020fde12[];
extern UnkPos_0208a254 data_020fde9a[][2];
extern u8 data_020fde20[][2];
extern UnkVal_0208a254 data_020fde84[];
extern const UnkVal_0208a254 data_020fde82[];

void func_0208c940(void *p, s32 a, s32 x, s32 y);
void func_0208a368(void *p, s32 y);
void func_0208d310(s32 x0, s32 y0, s32 x1, s32 y1, UnkRect_0208a254 *r);
void func_0208d3d8(s32 a, s32 b, UnkRect_0208a254 *r);

void func_0208a254(s32 y) {
    s32 k;
    UnkPos_0208a254 *pos;
    s32 v;
    s32 a;
    UnkRect_0208a254 r;

    func_0208c940(data_02120378->f0, -1, data_020fde6a[data_02120378->f1c].x, y);
    func_0208c940(data_02120378->f4, -1, data_020fde6a[data_02120378->f1c].x + 8, y + 8);
    func_0208a368(data_02120378->f0, y);
    func_0208a368(data_02120378->f4, y);
    for (k = 0; k < data_020fde12[data_02120378->f1c]; k++) {
        pos = &data_020fde9a[data_02120378->f1c][data_020fde20[data_02120378->f1c][k]];
        func_0208c940(data_02120378->f8[k], -1, pos->x, y + pos->y - data_020fde6a[data_02120378->f1c].y);
        func_0208a368(data_02120378->f8[k], y);
    }
    v = (u8)y;
    if (v >= 0xc0) {
        a = 0;
        v = 0;
    } else {
        a = v + data_020fde84[data_02120378->f1c].v;
    }
    if (a > 0xc0) {
        a = 0xc0;
    }
    func_0208d310(data_020fde6a[data_02120378->f1c].x, v,
                  data_020fde6a[data_02120378->f1c].x + data_020fde82[data_02120378->f1c].v, a, &r);
    func_0208d3d8(0, 0, &r);
}

#pragma thumb reset
