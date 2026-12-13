#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[4];
    u8 x40;
    u8 pad41[4];
    u8 x45;
    u8 pad46;
    u8 x47;
} UnkSub_0208419c;

typedef struct {
    u8 x0;
    u8 pad1[3];
    u16 x4;
    u8 pad6[2];
    UnkSub_0208419c *x8;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;

BOOL func_02084324(void);
BOOL func_0208d8f8(s32 key);
BOOL func_0208d928(s32 key);
BOOL func_0208d958(s32 key);
void func_02084380(s32 a);
void func_02089254(s32 se);
void func_0207f11c(void (*fn)(void));
void *func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_02085248(s32 dir);
void func_02084658(void);
void func_02085084(void);
void func_0208500c(void);

void func_0208419c(void) {
    if (data_0212030c.x8->x38 != NULL || data_0212030c.x8->x45 != 0 || func_02084324()) {
    } else if (func_0208d8f8(1)) {
        func_02084380(data_0212030c.x0);
    } else if (func_0208d8f8(2)) {
        func_02089254(7);
        data_0212030c.x8->x40 = 0xd;
        func_0207f11c(func_02084658);
    } else if (func_0208d928(0x200)) {
        if (data_0212030c.x4 == 0x91) {
            if (data_0212030c.x8->x47 == 0) {
                func_02089254(9);
                data_0212030c.x8->x47 = 1;
            }
        } else {
            func_02089254(0x13);
            data_0212030c.x8->x38 = func_0208e360(0, func_02085084, 0, 0x78);
        }
    } else if (func_0208d958(0x200)) {
        data_0212030c.x8->x47 = 0;
    } else if (func_0208d928(0x100)) {
        if (data_0212030c.x4 == 0) {
            if (data_0212030c.x8->x47 == 0) {
                func_02089254(9);
                data_0212030c.x8->x47 = 1;
            }
        } else {
            func_02089254(0x13);
            data_0212030c.x8->x38 = func_0208e360(0, func_0208500c, 0, 0x78);
        }
    } else if (func_0208d958(0x100)) {
        data_0212030c.x8->x47 = 0;
    } else if (func_0208d928(0x40)) {
        func_02085248(1);
    } else if (func_0208d958(0x40)) {
        data_0212030c.x8->x47 = 0;
    } else if (func_0208d928(0x80)) {
        func_02085248(3);
    } else if (func_0208d958(0x80)) {
        data_0212030c.x8->x47 = 0;
    } else if (func_0208d928(0x20)) {
        func_02085248(0);
    } else if (func_0208d928(0x10)) {
        func_02085248(2);
    }
}

#pragma thumb reset
