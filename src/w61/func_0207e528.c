#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62[3];
    u8 x65;
    u8 x66;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e528;

extern UnkStruct_02120280 *data_02120280;
extern u8 data_020fdee8[];
extern UnkPos_0207e528 data_020fd81c[];
extern u8 data_020fd7d6[];
extern UnkPos_0207e528 data_020fd7e6[];
extern u8 data_020fd7de[];
extern UnkPos_0207e528 data_020fd7ee[];
extern u8 data_020fd7e2[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208d988(void *rect);
void func_02089254(s32 se);
void func_0207e660(s32 sel);

void func_0207e528(void) {
    s16 rect[4];
    s32 i;

    if (!func_0208d988(data_020fdee8)) {
        goto fail;
    }
    for (i = 0; i < 10; i++) {
        func_0208d320(&data_020fd81c[i], data_020fd7d6, rect);
        if (func_0208d988(rect)) {
            if (data_02120280->x61 != i) {
                goto fail;
            }
            func_0207e660(i);
            goto clear;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7e6[i], data_020fd7de, rect);
        if (func_0208d988(rect)) {
            if (data_02120280->x61 != i + 10) {
                goto fail;
            }
            func_0207e660(i + 10);
            if (i != 0) {
                goto clear;
            }
            data_02120280->x65++;
            if (data_02120280->x65 >= 0x28) {
                if (data_02120280->x66 == 0) {
                    func_02089254(9);
                    data_02120280->x61 = -1;
                    return;
                }
                data_02120280->x60 = 0x10;
                data_02120280->x65 -= 7;
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7ee[i], data_020fd7e2, rect);
        if (func_0208d988(rect)) {
            if (data_02120280->x61 != i + 12) {
                goto fail;
            }
            func_0207e660(i + 12);
            goto clear;
        }
    }
fail:
    func_0207e660(-1);
clear:
    data_02120280->x65 = 0;
}

#pragma thumb reset
