#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
} UnkPos_020fdb98;

typedef struct {
    void *f0;
    void *f4[3];    /* 0x04 */
    void *f10[3];   /* 0x10 */
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c data_0212032c;
extern u8 data_020fdb8c[];
extern UnkPos_020fdb98 data_020fdb98[];
s32 func_02088c6c(s32 i);
void *func_0208cadc(s32 a, s32 b, s32 c);
void func_0208c940(void *p, s32 a, s32 x, s32 y);
void func_0208c9d8(void *p, s32 a, s32 b);

void func_020865c4(void) {
    s32 i;
    s32 sel;
    s32 j;
    for (i = 0; i < 3; i++) {
        sel = func_02088c6c(i);
        if (sel == 0xff) {
            sel = 3;
        } else {
            data_0212032c.f4->f10[i] = func_0208cadc(0, 0x11, 1);
            j = i + 3;
            func_0208c940(data_0212032c.f4->f10[i], -1, data_020fdb98[j].x, data_020fdb98[j].y);
            func_0208c9d8(data_0212032c.f4->f10[i], -1, 3);
        }
        data_0212032c.f4->f4[i] = func_0208cadc(0, data_020fdb8c[sel], 1);
        func_0208c940(data_0212032c.f4->f4[i], -1, data_020fdb98[i].x, data_020fdb98[i].y);
        func_0208c9d8(data_0212032c.f4->f4[i], -1, 3);
    }
}

#pragma thumb reset
