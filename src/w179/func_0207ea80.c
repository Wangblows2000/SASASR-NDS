#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void func_0208e3c4(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

typedef struct { u8 pad0[0x40]; void *obj; } UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
OamAttr_w179 *func_0208c84c(void *obj, int idx);
void func_0207e7a8(int a, int y);
void func_0207eabc(void *task);

void func_0207ea80(void *task) {
    int x;
    int y;
    GetObjPos_w179(func_0208c84c(data_02120280->obj, 0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_0207e7a8(4, y);
    if (y >= 0xc0) {
        func_0208e3c4(task, func_0207eabc);
    }
}

#pragma thumb reset
