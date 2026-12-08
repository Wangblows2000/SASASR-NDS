#include <nitro/types.h>

typedef struct {
    u8 a;
    u8 b;
} Pair_02007e44;

typedef struct {
    u8 pad[0x4c];
    void *f4c;
} UnkG_02007e44;

extern Pair_02007e44 data_020ec294;
extern Pair_02007e44 data_020ec298;
extern UnkG_02007e44 *data_027e006c;

void func_02007af4(void *, s32, void *);

#pragma thumb on

void func_02007e44(void *o, u32 mode)
{
    Pair_02007e44 a;
    Pair_02007e44 b;

    switch (mode) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 11:
        func_02007af4(o, 4, NULL);
        func_02007af4(o, 7, NULL);
        func_02007af4(o, 11, NULL);
        break;
    case 2:
        func_02007af4(o, 9, NULL);
        a = data_020ec294;
        func_02007af4(o, 1, &a);
        func_02007af4(o, 7, NULL);
        func_02007af4(o, 0, NULL);
        break;
    case 3:
        func_02007af4(o, 9, NULL);
        b = data_020ec298;
        func_02007af4(data_027e006c->f4c, 1, &b);
        func_02007af4(o, 5, NULL);
        func_02007af4(o, 7, NULL);
        break;
    case 8:
        func_02007af4(o, 9, NULL);
        func_02007af4(o, 4, NULL);
        func_02007af4(o, 7, NULL);
        break;
    case 10:
        func_02007af4(o, 3, NULL);
        func_02007af4(o, 7, NULL);
        break;
    case 16:
        func_02007af4(o, 7, NULL);
        break;
    case 0:
    case 1:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
}

#pragma thumb reset
