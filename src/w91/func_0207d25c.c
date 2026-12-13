#include <nitro/types.h>

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 x11d;
    s8 x11e;
    u8 pad11f[2];
    u8 x121;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d25c;

extern UnkStruct_0212027c *data_0212027c;
extern u8 data_020fdee8[];
extern UnkPos_0207d25c data_020fd564[];
extern u8 data_020fd51a[];
extern u8 *data_0210d824[];
extern UnkPos_0207d25c data_020fd52c[];
extern UnkPos_0207d25c data_020fd53c[];
extern u8 data_020fd51e[];
extern UnkPos_0207d25c data_020fd524[];
extern u8 data_020fd516[];
extern u8 data_020fd50a[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208daa8(void *rect);
void func_0207d914(int id);
void func_0207da0c(void);
void func_0207d430(void);
void func_0207d458(void);

#pragma thumb on
void func_0207d25c(void)
{
    s16 rect[4];
    s32 i;

    data_0212027c->x11c = 0;
    if (!func_0208daa8(data_020fdee8)) {
        return;
    }
    for (i = 0; i < 0x2f; i++) {
        func_0208d320(&data_020fd564[i], data_020fd51a, rect);
        if (func_0208daa8(rect)) {
            if (data_0212027c->x11e != i) {
                return;
            }
            data_0212027c->x11c = data_0210d824[data_0212027c->x11d][i];
            if (data_0212027c->x11d == 1) {
                func_0207d914(0);
            }
            data_0212027c->x121 = i;
            func_0207da0c();
            return;
        }
    }
    for (i = 2; i < 4; i++) {
        func_0208d320(&data_020fd52c[i], &data_020fd53c[i], rect);
        if (func_0208daa8(rect)) {
            if (data_0212027c->x11e != i + 0x2f) {
                return;
            }
            data_0212027c->x11c = data_020fd51e[i];
            if (data_0212027c->x11d == 1) {
                func_0207d914(0);
            }
            data_0212027c->x121 = i + 0x2f;
            func_0207da0c();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd524[i], data_020fd516, rect);
        if (func_0208daa8(rect)) {
            if (data_0212027c->x11e != i + 0x33) {
                return;
            }
            data_0212027c->x11c = data_020fd50a[i];
            data_0212027c->x121 = i + 0x33;
            func_0207da0c();
            return;
        }
    }
    func_0208d320(&data_020fd52c[0], &data_020fd53c[0], rect);
    if (func_0208daa8(rect)) {
        if (data_0212027c->x11e != 0x2f) {
            return;
        }
        func_0207d430();
        data_0212027c->x121 = 0x2f;
        func_0207da0c();
        return;
    }
    func_0208d320(&data_020fd52c[1], &data_020fd53c[1], rect);
    if (func_0208daa8(rect)) {
        if (data_0212027c->x11e != 0x30) {
            return;
        }
        func_0207d458();
        data_0212027c->x121 = 0x30;
        func_0207da0c();
    }
}
#pragma thumb reset
