#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
} UnkObj_02081f44;

typedef struct {
    u8 pad0[0x10];
    UnkObj_02081f44 *x10[5];
    UnkObj_02081f44 *x24[5];
    u8 pad38[0xa];
    u16 x42[3];
    u16 x48[4];
    u8 pad50;
    u8 x51;
} UnkStruct_02081f44;

typedef struct {
    u32 x0;
    UnkStruct_02081f44 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
extern u8 data_020fd988[];
extern u8 data_020fd98b[];

UnkObj_02081f44 *func_0208cac0(s32 a, s32 b);
void func_0208ca74(s32 a, s32 b, void *c);

void func_02081f44(void) {
    s32 n = data_021202f8.x4->x51;
    s32 i;
    u32 j;
    u32 k;

    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        data_021202f8.x4->x10[i] = func_0208cac0(0, 0x2e);
        data_021202f8.x4->x24[i] = func_0208cac0(0, 0x18);
    }
    for (j = 0; j < 3; j++) {
        func_0208ca74(0, data_020fd988[j], data_021202f8.x4->x10[0]);
        data_021202f8.x4->x42[j] = data_021202f8.x4->x10[0]->x4 & 0x3ff;
    }
    for (k = 0; k < 4; k++) {
        func_0208ca74(0, data_020fd98b[k], data_021202f8.x4->x24[0]);
        data_021202f8.x4->x48[k] = data_021202f8.x4->x24[0]->x4 & 0x3ff;
    }
    for (i = 0; i < n; i++) {
        data_021202f8.x4->x10[i]->x4 = (data_021202f8.x4->x10[i]->x4 & ~0xc00) | 0xc00;
        data_021202f8.x4->x24[i]->x4 = (data_021202f8.x4->x24[i]->x4 & ~0xc00) | 0xc00;
    }
}

#pragma thumb reset
