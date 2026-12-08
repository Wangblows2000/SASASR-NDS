#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void *win;      /* 0x0c */
    u8 pad10[0x41];
    u8 f51;         /* 0x51 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
s32 func_020cda5c(s32 a, s32 b);
void func_0208d278(void *w, s32 a);
void func_02082688(s32 idx, s32 slot);
void func_0208275c(s32 idx, s32 slot);
void func_0208d2e4(void *w);
void func_020827b8(void);

void func_02082620(void) {
    s32 n;
    s32 i;
    s32 base;
    s32 j;
    base = func_020cda5c(data_021202f8.f2, 0x1c);
    n = data_021202f8.obj->f51;
    func_0208d278(data_021202f8.obj->win, 0);
    if (n > 5) {
        n = 5;
    }
    for (i = 0, j = base; i < n; i++, j++) {
        func_02082688(j, i);
    }
    for (i = 0; i < n; i++, base++) {
        func_0208275c(base, i);
    }
    func_0208d2e4(data_021202f8.obj->win);
    func_020827b8();
}

#pragma thumb reset
