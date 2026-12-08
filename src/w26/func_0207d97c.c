#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct {
    u8 pad0[0x30];
    OamAttr *a[0x2f];   /* 0x30 */
    OamAttr *b[4];      /* 0xec */
    void *c[1];         /* 0xfc */
} UnkStruct_0212027c;
extern UnkStruct_0212027c *data_0212027c;
extern u8 data_020fd504[];
extern u8 data_020fd506[];
void func_0208c8d8(void *obj, int a, int b, int pal);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void func_0207d97c(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 0x2f) {
        setpal(data_0212027c->a[idx], data_020fd504[pal]);
        return;
    }
    j = idx - 0x2f;
    if (j < 4) {
        setpal(data_0212027c->b[j], data_020fd504[pal]);
        return;
    }
    func_0208c8d8(data_0212027c->c[idx - 0x33], -1, 0, data_020fd506[pal]);
}

#pragma thumb reset
