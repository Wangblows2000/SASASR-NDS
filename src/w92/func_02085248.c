#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[6];
    u8 x42;
    u8 pad43[4];
    u8 x47;
} UnkSub_02085248;

typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 pad3;
    u16 x4;
    u8 pad6[2];
    UnkSub_02085248 *x8;
} UnkObj_0212030c;

typedef struct {
    u8 pad0[0xf5];
    u8 xf5;
} UnkStruct_0208897c;

extern UnkObj_0212030c data_0212030c;

UnkStruct_0208897c *func_0208897c(void);
void func_02089254(s32 se);
void func_020848a0(void);
void func_020882bc(s32 a);
void *func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_0208500c(void);
void func_02085084(void);
void func_02085138(void);
void func_020851c0(void);

void func_02085248(s32 dir) {
    UnkStruct_0208897c *p = func_0208897c();
    s32 ret = 0;
    u8 s = data_0212030c.x0;

    if (s == 8 && p->xf5 == 0 && (dir == 0 || dir == 2)) {
        return;
    }
    switch (s) {
    case 0:
        if (dir == 1) {
            data_0212030c.x0 = 0xb;
        } else if (dir == 3) {
            data_0212030c.x2++;
        } else {
            ret = 2;
        }
        break;
    case 10:
        if (dir == 1) {
            data_0212030c.x2--;
        } else if (dir == 3) {
            data_0212030c.x0 = data_0212030c.x8->x42;
        } else {
            ret = 2;
        }
        break;
    case 11:
        if (dir == 1) {
            if (data_0212030c.x8->x47 == 0) {
                func_02089254(9);
                data_0212030c.x8->x47 = 1;
            }
            return;
        } else if (dir == 3) {
            data_0212030c.x0 = 0;
            data_0212030c.x2 = 0;
            data_0212030c.x4 = 0;
            func_020848a0();
            func_020882bc(0);
        } else {
            ret = 2;
        }
        break;
    case 12:
    case 13:
        data_0212030c.x8->x42 = s;
        if (dir == 1) {
            data_0212030c.x0 = 0xa;
            data_0212030c.x2 = 3;
            data_0212030c.x4 = 0x91;
            func_020848a0();
            func_020882bc(0x37);
        } else if (dir == 3) {
            if (data_0212030c.x8->x47 == 0) {
                func_02089254(9);
                data_0212030c.x8->x47 = 1;
            }
            return;
        } else if (s == 0xc) {
            data_0212030c.x0 = 0xd;
        } else {
            data_0212030c.x0 = 0xc;
        }
        break;
    default:
        if (dir == 1) {
            if (data_0212030c.x2 != 0) {
                data_0212030c.x2--;
            } else {
                func_02089254(0x13);
                data_0212030c.x8->x38 = func_0208e360(0, func_0208500c, 0, 0x78);
                return;
            }
        } else if (dir == 3) {
            if (data_0212030c.x2 < 3) {
                data_0212030c.x2++;
            } else {
                func_02089254(0x13);
                data_0212030c.x8->x38 = func_0208e360(0, func_02085084, 0, 0x78);
                return;
            }
        } else {
            ret = 2;
            if (s == 2) {
                data_0212030c.x0 = 3;
            } else if (s == 3) {
                data_0212030c.x0 = 2;
            } else if (s == 7) {
                data_0212030c.x0 = 8;
            } else if (s == 8) {
                data_0212030c.x0 = 7;
            } else {
                break;
            }
            func_02089254(8);
            func_02085138();
        }
        break;
    }
    if (ret != 2) {
        func_02089254(8);
        if (ret == 0) {
            func_020851c0();
        }
    }
}

#pragma thumb reset
