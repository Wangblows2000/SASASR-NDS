#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[0x15];
    u8 x51;
    u8 pad52[7];
    u8 x59;
} UnkStruct_0208298c;

typedef struct {
    u8 x0;
    u8 pad1;
    u16 x2;
    UnkStruct_0208298c *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;

void func_02089254(s32 se);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_02082834(void *task);
void func_02082a9c(void);
void func_02082620(void);
void func_020882bc(s32 a);
void func_02082958(void);

void func_0208298c(s32 dir) {
    BOOL ok = TRUE;
    s32 sel = data_021202f8.x0;

    switch (sel) {
    case 0:
        if (dir == 1) {
            if (data_021202f8.x2 == 0) {
                data_021202f8.x0 = 4;
                break;
            }
            func_02089254(0x13);
            data_021202f8.x4->x38 = func_0208e360(0, func_02082834, 0, 0x78);
            return;
        }
        if (data_021202f8.x4->x51 > 1) {
            data_021202f8.x0 = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 1:
    case 2:
        if (dir == 1) {
            data_021202f8.x0 = sel - 1;
            break;
        }
        if (data_021202f8.x4->x51 > sel + 1) {
            data_021202f8.x0 = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 3:
        if (dir == 1) {
            data_021202f8.x0 = sel - 1;
            break;
        }
        func_02082a9c();
        return;
    case 4:
        if (dir == 1) {
            ok = FALSE;
            break;
        }
        data_021202f8.x2 = 0;
        data_021202f8.x0 = 0;
        func_02082620();
        func_020882bc(0);
        break;
    }
    if (!ok) {
        if (data_021202f8.x4->x59 == 0) {
            func_02089254(9);
            data_021202f8.x4->x59 = 1;
        }
        return;
    }
    func_02089254(8);
    func_02082958();
}

#pragma thumb reset
