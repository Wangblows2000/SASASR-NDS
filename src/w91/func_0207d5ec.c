#include <nitro/types.h>

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 x11d;
    s8 x11e;
    u8 pad11f[2];
    s8 x121;
    u8 x122;
    u8 x123;
    u8 x124;
    u8 x125;
} UnkStruct_0212027c;

extern UnkStruct_0212027c *data_0212027c;
extern u8 *data_0210d824[];
extern u8 data_020fd51e[];
extern u8 data_020fd50a[];

BOOL func_0208d928(int key);
BOOL func_0208d8f8(int key);
BOOL func_0208d958(int key);
void func_0207da9c(int dir);
void func_02089254(s32 se);
void func_0207d914(int id);
void func_0207d430(void);
void func_0207d458(void);

#pragma thumb on
void func_0207d5ec(void)
{
    int sel;

    if (func_0208d928(0x20)) {
        func_0207da9c(0);
    }
    if (func_0208d928(0x40)) {
        func_0207da9c(1);
    }
    if (func_0208d928(0x10)) {
        func_0207da9c(2);
    }
    if (func_0208d928(0x80)) {
        func_0207da9c(3);
    }
    if (func_0208d8f8(1)) {
        sel = data_0212027c->x121;
        if (sel < 0x2f) {
            if (data_0212027c->x124 == 0) {
                func_02089254(9);
                return;
            }
            data_0212027c->x11c = data_0210d824[data_0212027c->x11d][sel];
            if (data_0212027c->x11d == 1) {
                func_0207d914(0);
            }
            return;
        }
        if (sel - 0x2f < 4) {
            switch (sel - 0x2f) {
            case 0:
                func_0207d430();
                return;
            case 1:
                func_0207d458();
                return;
            case 2:
                if (data_0212027c->x124 == 0) {
                    func_02089254(9);
                    return;
                }
                break;
            case 3:
                if (data_0212027c->x123 == 0) {
                    func_02089254(9);
                    return;
                }
                break;
            }
            if (data_0212027c->x11d == 1) {
                func_0207d914(0);
            }
            data_0212027c->x11c = data_020fd51e[sel - 0x2f];
            return;
        }
        data_0212027c->x11c = data_020fd50a[sel - 0x33];
    }
    if (func_0208d928(2)) {
        if (data_0212027c->x123 == 0) {
            if (data_0212027c->x125 == 0) {
                func_02089254(9);
                data_0212027c->x125 = 1;
            }
            return;
        }
        data_0212027c->x11c = 0x80;
    } else if (func_0208d958(2)) {
        data_0212027c->x125 = 0;
    }
    if (func_0208d8f8(0x400)) {
        func_0207d430();
    }
    if (func_0208d8f8(0x800)) {
        func_0207d458();
    }
}
#pragma thumb reset
