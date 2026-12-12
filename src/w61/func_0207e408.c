#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62;
    u8 x63;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e408;

extern UnkStruct_02120280 *data_02120280;
extern u8 data_020fdee8[];
extern UnkPos_0207e408 data_020fd81c[];
extern u8 data_020fd7d6[];
extern u8 data_020fd7f6[];
extern UnkPos_0207e408 data_020fd7e6[];
extern u8 data_020fd7de[];
extern u8 data_020fd7d3[];
extern UnkPos_0207e408 data_020fd7ee[];
extern u8 data_020fd7e2[];
extern u8 data_020fd7d0[];

void func_0208d320(void *pos, void *size, s16 *rect);
BOOL func_0208daa8(void *rect);
void func_0207e9ac(void);

void func_0207e408(void) {
    s16 rect[4];
    s32 i;

    data_02120280->x60 = 0;
    if (!func_0208daa8(data_020fdee8)) {
        return;
    }
    for (i = 0; i < 10; i++) {
        func_0208d320(&data_020fd81c[i], data_020fd7d6, rect);
        if (func_0208daa8(rect)) {
            if (data_02120280->x61 != i) {
                return;
            }
            data_02120280->x60 = data_020fd7f6[i];
            data_02120280->x63 = i;
            func_0207e9ac();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7e6[i], data_020fd7de, rect);
        if (func_0208daa8(rect)) {
            if (data_02120280->x61 != i + 10) {
                return;
            }
            data_02120280->x60 = data_020fd7d3[i];
            data_02120280->x63 = i + 10;
            func_0207e9ac();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_0208d320(&data_020fd7ee[i], data_020fd7e2, rect);
        if (func_0208daa8(rect)) {
            if (data_02120280->x61 != i + 12) {
                return;
            }
            data_02120280->x60 = data_020fd7d0[i];
            data_02120280->x63 = i + 12;
            func_0207e9ac();
            return;
        }
    }
}

#pragma thumb reset
