#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1b];
    s8 f1b;
    u8 f1c;
} UnkStruct_0208a148;

typedef struct {
    u8 v[4];
} UnkPos_0208a148;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect_0208a148;

extern UnkStruct_0208a148 *data_02120378;
extern u8 data_020fde12[];
extern UnkPos_0208a148 data_020fde9a[][2];
extern u8 data_020fde20[][2];
extern UnkPos_0208a148 data_020fde3e[];
extern s8 data_020fde2a[][2];
extern s8 data_020fde2b[][2];

void func_0208d320(UnkPos_0208a148 *pos, UnkPos_0208a148 *size, UnkRect_0208a148 *r);
BOOL func_0208d9e8(UnkRect_0208a148 *r);
BOOL func_0208d8f8(s32 a);
void func_0208a3b0(void);

void func_0208a148(void) {
    s32 k;
    s32 i;
    UnkRect_0208a148 r;

    for (k = 0; k < data_020fde12[data_02120378->f1c]; k++) {
        func_0208d320(&data_020fde9a[data_02120378->f1c][data_020fde20[data_02120378->f1c][k]],
                      &data_020fde3e[data_02120378->f1c], &r);
        if (func_0208d9e8(&r)) {
            data_02120378->f1b = k;
            break;
        }
    }
    if (func_0208d8f8(1)) {
        data_02120378->f1b = data_020fde2a[data_02120378->f1c][0];
    }
    if (func_0208d8f8(2)) {
        data_02120378->f1b = data_020fde2b[data_02120378->f1c][0];
    }
    for (i = 0; i < data_020fde12[data_02120378->f1c]; i++) {
        if (i == data_02120378->f1b) {
            func_0208a3b0();
            return;
        }
    }
    data_02120378->f1b = -1;
}

#pragma thumb reset
