#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[4];
    u16 x40;
    u8 pad42[0xf];
    u8 x51;
    u8 pad52;
    u8 x53;
    u8 pad54;
    u8 x55;
    u8 pad56;
    u8 x57;
    u8 x58;
} UnkStruct_02082228;

typedef struct {
    u8 x0;
    u8 pad1;
    u16 x2;
    UnkStruct_02082228 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;

s32 func_020882b0(void);
s32 func_020882a4(void);
void func_0207c410(void);
void func_0207c400(void);
void func_0207ca58(void);
s32 func_020cda5c(s32 a, s32 b);
s32 func_020cda84(s32 a, s32 b);
void func_02082620(void);
void func_02082958(void);
void func_02089254(s32 se);
void *func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_02082834(void);
void func_020828b4(void);

void func_02082228(void) {
    s32 r;

    if (data_021202f8.x4->x38 != NULL) {
        return;
    }
    if (data_021202f8.x4->x55 != 0) {
        data_021202f8.x4->x55--;
    }
    switch (func_020882b0()) {
    case 0:
        break;
    case 1:
        data_021202f8.x4->x57 = 1;
        func_0207c410();
        break;
    case 2:
        if (data_021202f8.x4->x55 == 0) {
            func_0207ca58();
            data_021202f8.x2 = func_020cda5c(func_020882a4() * data_021202f8.x4->x40, data_021202f8.x4->x53);
            func_02082620();
            data_021202f8.x4->x55 = 4;
        }
        break;
    case 3:
        data_021202f8.x4->x57 = 0;
        func_0207c400();
        data_021202f8.x2 = func_020cda5c(func_020882a4() * data_021202f8.x4->x40, data_021202f8.x4->x53);
        func_02089254(0x13);
        func_02082620();
        r = func_020cda84(data_021202f8.x2, 0x1c);
        if (r == 0) {
            func_02082958();
        } else if (r < 0xe) {
            data_021202f8.x4->x38 = func_0208e360(0, func_02082834, 0, 0x78);
        } else {
            data_021202f8.x4->x38 = func_0208e360(0, func_020828b4, 0, 0x78);
        }
        break;
    case 4:
        if (data_021202f8.x2 == 0) {
            if (data_021202f8.x4->x58 == 0) {
                func_02089254(9);
                data_021202f8.x4->x58 = 1;
            }
        } else {
            func_02089254(0x13);
            data_021202f8.x4->x38 = func_0208e360(0, func_02082834, 0, 0x78);
        }
        break;
    case 6:
        if (data_021202f8.x4->x51 <= 4 || data_021202f8.x2 == data_021202f8.x4->x40) {
            if (data_021202f8.x4->x58 == 0) {
                func_02089254(9);
                data_021202f8.x4->x58 = 1;
            }
        } else {
            func_02089254(0x13);
            data_021202f8.x4->x38 = func_0208e360(0, func_020828b4, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_021202f8.x4->x58 = 0;
        break;
    }
}

#pragma thumb reset
