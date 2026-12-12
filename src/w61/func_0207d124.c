#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x11e];
    s8 x11e;
    u8 pad11f[4];
    u8 x123;
    u8 x124;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d124;

extern UnkStruct_0212027c *data_0212027c;
extern u8 data_020fdee8[];
extern UnkPos_0207d124 data_020fd564[];
extern u8 data_020fd51a[];
extern UnkPos_0207d124 data_020fd52c[];
extern UnkPos_0207d124 data_020fd53c[];
extern s32 data_0210d83c[];
extern UnkPos_0207d124 data_020fd524[];
extern u8 data_020fd516[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208d9e8(void *rect);
void func_02089254(s32 se);

void func_0207d124(void) {
    s16 rect[4];
    s32 i;

    if (!func_0208d9e8(data_020fdee8)) {
        return;
    }
    data_0212027c->x11e = -1;
    for (i = 0; i < 0x2f; i++) {
        func_0208d320(&data_020fd564[i], data_020fd51a, rect);
        if (func_0208d9e8(rect)) {
            if (data_0212027c->x124 == 0) {
                func_02089254(9);
                return;
            }
            func_02089254(0);
            data_0212027c->x11e = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        func_0208d320(&data_020fd52c[i], &data_020fd53c[i], rect);
        if (func_0208d9e8(rect)) {
            if ((i == 3 && data_0212027c->x123 == 0) || (i == 2 && data_0212027c->x124 == 0)) {
                func_02089254(9);
                return;
            }
            func_02089254(data_0210d83c[i]);
            data_0212027c->x11e = i + 0x2f;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd524[i], data_020fd516, rect);
        if (func_0208d9e8(rect)) {
            func_02089254(0);
            data_0212027c->x11e = i + 0x33;
            return;
        }
    }
}

#pragma thumb reset
