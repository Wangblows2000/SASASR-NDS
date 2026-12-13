#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void func_0208e3c4(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

typedef struct { u8 pad0[0x28]; OamAttr_w179 *oam; } UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
void func_0207e7a8(int a, int y);
void func_0207e23c(void *task);

void func_0207e1f4(void *task) {
    int x;
    int y;
    GetObjPos_w179(data_02120280->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x7a) {
        func_0207e7a8(2, y);
        return;
    }
    func_0207e7a8(2, 0x7a);
    func_0207e7a8(3, 0xc0);
    func_0208e3c4(task, func_0207e23c);
}

#pragma thumb reset
