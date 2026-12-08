#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { void *task; OamAttr *oam; u8 x8; u8 x9; } UnkStruct_02120224;

extern UnkStruct_02120224 *data_02120224;
extern u8 data_020fd464[];
void *func_0208d638(u32 size, int align);
OamAttr *func_0208cac0(int a, int b);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207c268(void *task);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void func_0207c1b4(int idx) {
    data_02120224 = func_0208d638(0xc, 4);
    data_02120224->x8 = idx;
    data_02120224->oam = func_0208cac0(0, 0x47);
    data_02120224->oam->attr2 = (data_02120224->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(data_02120224->oam, data_020fd464[idx]);
    data_02120224->oam->attr01 = (data_02120224->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
    data_02120224->task = func_0208e360(1, func_0207c268, 0, 0x78);
}

#pragma thumb reset
