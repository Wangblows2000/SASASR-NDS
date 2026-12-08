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

extern u8 *data_0212027c;
OamAttr_r1 *func_0208c84c(void *obj, int idx);
void func_0207d77c(int a, int b, int y);
void func_0207dd68(void *task);

void func_0207dd20(void *task) {
    int x;
    int y;
    GetObjPos_r1(func_0208c84c(*(void **)(data_0212027c + 0xfc), 0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_0207d77c(data_0212027c[0x11d], 4, y);
    if (y >= 0xc0) {
        func_0208e3c4(task, func_0207dd68);
    }
}

#pragma thumb reset
