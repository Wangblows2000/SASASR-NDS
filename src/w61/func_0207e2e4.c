#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x61];
    s8 x61;
    u8 pad62[4];
    u8 x66;
    u8 x67;
    u8 x68;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e2e4;

extern UnkStruct_02120280 *data_02120280;
extern u8 data_020fdee8[];
extern UnkPos_0207e2e4 data_020fd81c[];
extern u8 data_020fd7d6[];
extern UnkPos_0207e2e4 data_020fd7e6[];
extern u8 data_020fd7de[];
extern UnkPos_0207e2e4 data_020fd7ee[];
extern u8 data_020fd7e2[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208d9e8(void *rect);
void func_02089254(s32 se);

void func_0207e2e4(void) {
    s16 rect[4];
    s32 i;

    if (!func_0208d9e8(data_020fdee8)) {
        return;
    }
    data_02120280->x61 = -1;
    for (i = 0; i < 10; i++) {
        func_0208d320(&data_020fd81c[i], data_020fd7d6, rect);
        if (func_0208d9e8(rect)) {
            if (data_02120280->x67 == 0) {
                func_02089254(9);
                return;
            }
            func_02089254(0);
            data_02120280->x61 = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7e6[i], data_020fd7de, rect);
        if (func_0208d9e8(rect)) {
            if ((i == 0 && data_02120280->x66 == 0) || (i == 1 && data_02120280->x68 == 0)) {
                func_02089254(9);
                return;
            }
            func_02089254(0);
            data_02120280->x61 = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7ee[i], data_020fd7e2, rect);
        if (func_0208d9e8(rect)) {
            func_02089254(0);
            data_02120280->x61 = i + 12;
            return;
        }
    }
}

#pragma thumb reset
