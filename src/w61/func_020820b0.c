#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[0x14];
    s8 x50;
    u8 x51;
    u8 pad52[5];
    u8 x57;
    u8 pad58;
    u8 x59;
} UnkStruct_020820b0;

typedef struct {
    u8 x0;
    u8 pad1[3];
    UnkStruct_020820b0 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
extern u8 data_020fdee8[];
extern u8 data_020fd990[5][8];

BOOL func_0208d9e8(void *rect);
BOOL func_0208daa8(void *rect);
BOOL func_0208d8f8(s32 key);
BOOL func_0208d928(s32 key);
BOOL func_0208d958(s32 key);
void func_0207c3bc(s32 a);
void func_02082958(void);
void func_02089254(s32 se);
void func_020882d4(void);
void func_02082a9c(void);
void func_02082a58(void);
void func_0208298c(s32 dir);

void func_020820b0(void) {
    s32 i;

    if (data_021202f8.x4->x38 != NULL || data_021202f8.x4->x57 != 0) {
        return;
    }
    if (func_0208d9e8(data_020fdee8)) {
        data_021202f8.x4->x50 = -1;
        for (i = 0; i < sizeof(data_020fd990) / sizeof(data_020fd990[0]); i++) {
            if (func_0208d9e8(data_020fd990[i])) {
                if (i < 4) {
                    data_021202f8.x4->x50 = i;
                    break;
                }
                func_0207c3bc(1);
                data_021202f8.x0 = i;
                func_02082958();
                return;
            }
        }
    }
    if (func_0208daa8(data_020fdee8)) {
        for (i = 0; i < 4; i++) {
            if (func_0208daa8(data_020fd990[i])) {
                if (data_021202f8.x4->x50 != i) {
                    break;
                }
                if (i >= data_021202f8.x4->x51) {
                    func_02089254(9);
                    break;
                }
                func_0207c3bc(1);
                data_021202f8.x0 = i;
                func_02082958();
                return;
            }
        }
    }
    if (func_0208d8f8(1)) {
        func_0207c3bc(1);
        func_020882d4();
    } else if (func_0208d8f8(2)) {
        func_0207c3bc(0);
    } else if (func_0208d928(0x200)) {
        func_02082a9c();
    } else if (func_0208d958(0x200)) {
        data_021202f8.x4->x59 = 0;
    } else if (func_0208d928(0x100)) {
        func_02082a58();
    } else if (func_0208d958(0x100)) {
        data_021202f8.x4->x59 = 0;
    } else if (func_0208d928(0x40)) {
        func_0208298c(1);
    } else if (func_0208d958(0x40)) {
        data_021202f8.x4->x59 = 0;
    } else if (func_0208d928(0x80)) {
        func_0208298c(3);
    } else if (func_0208d958(0x80)) {
        data_021202f8.x4->x59 = 0;
    }
}

#pragma thumb reset
