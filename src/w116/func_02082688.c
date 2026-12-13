#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 name[0x2a];
} UnkEnt_02082688;

typedef struct {
    UnkEnt_02082688 *x0;
    void *x4;
    void *x8;
    void *xc;
    u8 pad10[0x41];
    u8 x51;
} UnkStruct_02082688;

typedef struct {
    u8 x0;
    u8 pad1[3];
    UnkStruct_02082688 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;

s32 func_0208e058(const u8 *s, s32 max);
void func_020d5174(void *dst, s32 v, u32 n);
void func_0208d190(void *win, s32 x, s32 y, s32 a, s32 b, u16 *str, s32 c);

void func_02082688(s32 idx, s32 row) {
    u16 wbuf[17];
    s32 y;
    s32 len;
    s32 i;
    s32 n;

    len = func_0208e058(data_021202f8.x4->x0[idx].name, 0x20);
    y = row * 0x1c;
    if (idx >= data_021202f8.x4->x51) {
        return;
    }
    if (len <= 0x10) {
        y += 6;
    }
    func_020d5174(wbuf, 0, 0x22);
    n = (len <= 0x10) ? len : 0x10;
    for (i = 0; i < n; i++) {
        wbuf[i] = data_021202f8.x4->x0[idx].name[i];
    }
    func_0208d190(data_021202f8.x4->xc, 10, y, 2, 10, wbuf, 1);
    if (len > 0x10) {
        func_020d5174(wbuf, 0, 0x22);
        len -= 0x10;
        for (i = 0; i < len; i++) {
            wbuf[i] = data_021202f8.x4->x0[idx].name[0x10 + i];
        }
        y += 0xc;
        func_0208d190(data_021202f8.x4->xc, 10, y, 2, 10, wbuf, 1);
    }
}

#pragma thumb reset
