#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void func_0208e3c4(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

extern u8 *data_0212027c;
void func_0207d77c(int a, int b, int y);
void func_0207dda8(void *task);

void func_0207dd68(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)(data_0212027c + 0xc0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_0207d77c(data_0212027c[0x11d], 3, y);
    if (y >= 0xc0) {
        func_0208e3c4(task, func_0207dda8);
    }
}

#pragma thumb reset
