#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_r1;
void func_0208e3c4(void *task, void (*fn)(void *));

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */
static inline void GetObjPos_r1(const OamAttr_r1 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

typedef struct { u8 pad0[0x1c]; OamAttr_r1 *oam; } UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
void func_0207e7a8(int a, int y);
void func_0207e1f4(void *task);

void func_0207e1ac(void *task) {
    int x;
    int y;
    GetObjPos_r1(data_02120280->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x63) {
        func_0207e7a8(1, y);
        return;
    }
    func_0207e7a8(1, 0x63);
    func_0207e7a8(2, 0xc0);
    func_0208e3c4(task, func_0207e1f4);
}

#pragma thumb reset
