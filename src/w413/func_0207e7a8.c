// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr_0207e7a8;
typedef struct {
    void *f0[4];               /* 0x00 */
    OamAttr_0207e7a8 *a[10];   /* 0x10 */
    OamAttr_0207e7a8 *b[2];    /* 0x38 */
    void *c[2];                /* 0x40 */
    void *f48[4];              /* 0x48 */
} UnkStruct_0207e7a8;
typedef struct { u8 v[5]; } B5_0207e7a8;
typedef struct { u16 x; u16 y; } Pos_0207e7a8;

extern UnkStruct_0207e7a8 *data_02120280;
extern B5_0207e7a8 data_020fd8bc;
extern B5_0207e7a8 data_020fd8c4;
extern B5_0207e7a8 data_020fd8b4;
extern const Pos_0207e7a8 data_020fd81c[];
extern Pos_0207e7a8 data_020fd7e6[];
extern Pos_0207e7a8 data_020fd7ee[];

void func_0208d284(void *a, u32 x, int y, void *b, int c);
void func_0208c858(void *obj, int a, int b, int c);
void func_0208c940(void *obj, int a, u32 x, int y);

static inline void ClrEffect_0207e7a8(OamAttr_0207e7a8 *o) {
    o->attr01 &= ~0x3e000300;
}

static inline void SetPos_0207e7a8(OamAttr_0207e7a8 *o, int x, int y) {
    o->attr01 = (o->attr01 & ~0x01ff00ff) | (u8)y | ((x & 0x1ff) << 16);
}

void func_0207e7a8(int idx, int y) {
    B5_0207e7a8 na = data_020fd8bc;
    B5_0207e7a8 nb = data_020fd8c4;
    B5_0207e7a8 nc = data_020fd8b4;
    int k;
    int i;
    int b;
    i = 0;
    b = idx * 3;
    k = b;
    for (; i < na.v[idx]; i++, k++) {
        ClrEffect_0207e7a8(data_02120280->a[k]);
        SetPos_0207e7a8(data_02120280->a[k], data_020fd81c[k].x, y);
    }
    if (idx < 4) {
        func_0208d284(data_02120280->f0[idx], data_020fd81c[b].x, y, data_02120280->f48[idx], 2);
    }
    for (i = 0; i < nb.v[idx]; i++) {
        ClrEffect_0207e7a8(data_02120280->b[i]);
        SetPos_0207e7a8(data_02120280->b[i], data_020fd7e6[i].x, y);
    }
    for (i = 0; i < nc.v[idx]; i++) {
        func_0208c858(data_02120280->c[i], -1, 0, 0);
        func_0208c940(data_02120280->c[i], -1, data_020fd7ee[i].x, y);
    }
}

#pragma thumb reset
