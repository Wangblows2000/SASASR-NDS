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
void func_0207d77c(int a, int b, int y);
void func_0207d05c(void *task);

void func_0207d000(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)(data_0212027c + 0x90), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x7d) {
        func_0207d77c(data_0212027c[0x11d], 2, y);
        return;
    }
    func_0207d77c(data_0212027c[0x11d], 2, 0x7d);
    func_0207d77c(data_0212027c[0x11d], 3, 0xc0);
    func_0208e3c4(task, func_0207d05c);
}

#pragma thumb reset
