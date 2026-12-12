#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1c];
    u8 f1c;
} UnkWork_02086a54;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_02086a54 *f4;
} UnkStruct_02086a54;

extern UnkStruct_02086a54 data_0212032c;

void func_02089254(s32 se);
void func_02086a08(void);

void func_02086a54(s32 dir) {
    BOOL snd = TRUE;
    u8 col;
    s32 t;

    switch (data_0212032c.f0) {
    case 0:
        data_0212032c.f4->f1c = 0;
        if (dir == 0) {
            data_0212032c.f0 = 2;
        } else if (dir == 2) {
            data_0212032c.f0 = 1;
        } else if (dir == 1) {
            data_0212032c.f0 = 3;
        } else {
            data_0212032c.f0 = 4;
        }
        break;
    case 1:
        data_0212032c.f4->f1c = 1;
        if (dir == 0) {
            data_0212032c.f0 = 0;
        } else if (dir == 2) {
            data_0212032c.f0 = 2;
        } else if (dir == 1) {
            data_0212032c.f0 = 3;
        } else {
            data_0212032c.f0 = 5;
        }
        break;
    case 2:
        data_0212032c.f4->f1c = 2;
        if (dir == 0) {
            data_0212032c.f0 = 1;
        } else if (dir == 2) {
            data_0212032c.f0 = 0;
        } else if (dir == 1) {
            data_0212032c.f0 = 3;
        } else {
            data_0212032c.f0 = 6;
        }
        break;
    case 3:
        col = data_0212032c.f4->f1c;
        t = col + 4;
        if (dir == 1) {
            data_0212032c.f0 = t;
        } else if (dir == 3) {
            data_0212032c.f0 = col;
        } else {
            snd = FALSE;
        }
        break;
    case 4:
        col = 0;
        data_0212032c.f4->f1c = col;
        if (dir == 0) {
            data_0212032c.f0 = 6;
        } else if (dir == 2) {
            data_0212032c.f0 = 5;
        } else if (dir == 1) {
            data_0212032c.f0 = col;
        } else {
            data_0212032c.f0 = 3;
        }
        break;
    case 5:
        col = 1;
        data_0212032c.f4->f1c = col;
        if (dir == 0) {
            data_0212032c.f0 = 4;
        } else if (dir == 2) {
            data_0212032c.f0 = 6;
        } else if (dir == 1) {
            data_0212032c.f0 = col;
        } else {
            data_0212032c.f0 = 3;
        }
        break;
    case 6:
        col = 2;
        data_0212032c.f4->f1c = col;
        if (dir == 0) {
            data_0212032c.f0 = 5;
        } else if (dir == 2) {
            data_0212032c.f0 = 4;
        } else if (dir == 1) {
            data_0212032c.f0 = col;
        } else {
            data_0212032c.f0 = 3;
        }
        break;
    }
    if (snd) {
        func_02089254(8);
        func_02086a08();
    }
}

#pragma thumb reset
