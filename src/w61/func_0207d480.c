#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 pad11d;
    s8 x11e;
    u8 pad11f[3];
    u8 x122;
    u8 x123;
    u8 x124;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d480;

extern UnkStruct_0212027c *data_0212027c;
extern u8 data_020fdee8[];
extern UnkPos_0207d480 data_020fd564[];
extern u8 data_020fd51a[];
extern UnkPos_0207d480 data_020fd52c[];
extern UnkPos_0207d480 data_020fd53c[];
extern UnkPos_0207d480 data_020fd524[];
extern u8 data_020fd516[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208d988(void *rect);
void func_02089254(s32 se);
void func_0207d5bc(s32 sel);

void func_0207d480(void) {
    s16 rect[4];
    s32 i;

    if (!func_0208d988(data_020fdee8)) {
        goto fail;
    }
    for (i = 0; i < 0x2f; i++) {
        func_0208d320(&data_020fd564[i], data_020fd51a, rect);
        if (func_0208d988(rect)) {
            if (data_0212027c->x11e != i) {
                goto fail;
            }
            func_0207d5bc(i);
            goto clear;
        }
    }
    for (i = 2; i < 4; i++) {
        func_0208d320(&data_020fd52c[i], &data_020fd53c[i], rect);
        if (func_0208d988(rect)) {
            if (data_0212027c->x11e != i + 0x2f) {
                goto fail;
            }
            func_0207d5bc(i + 0x2f);
            if (i == 3) {
                data_0212027c->x122++;
                if (data_0212027c->x122 >= 0x28) {
                    if (data_0212027c->x123 == 0) {
                        func_02089254(9);
                        data_0212027c->x11e = -1;
                        return;
                    }
                    data_0212027c->x11c = 0x80;
                    data_0212027c->x122 -= 7;
                }
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd524[i], data_020fd516, rect);
        if (func_0208d988(rect)) {
            if (data_0212027c->x11e != i + 0x33) {
                goto fail;
            }
            func_0207d5bc(i + 0x33);
            goto clear;
        }
    }
fail:
    func_0207d5bc(-1);
clear:
    data_0212027c->x122 = 0;
}

#pragma thumb reset
