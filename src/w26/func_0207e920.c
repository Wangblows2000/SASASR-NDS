#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct {
    u8 pad0[0x10];
    OamAttr *a[10];     /* 0x10 */
    OamAttr *b[2];      /* 0x38 */
    void *c[1];         /* 0x40 */
} UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
extern u8 data_020fd7ce[];
extern u8 data_020fd7c8[];
void func_0208c8d8(void *obj, int a, int b, int pal);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void func_0207e920(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 10) {
        setpal(data_02120280->a[idx], data_020fd7ce[pal]);
        return;
    }
    j = idx - 10;
    if (j < 2) {
        setpal(data_02120280->b[j], data_020fd7ce[pal]);
        return;
    }
    func_0208c8d8(data_02120280->c[idx - 12], -1, 0, data_020fd7c8[pal]);
}

#pragma thumb reset
