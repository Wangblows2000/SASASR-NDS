#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { void *task; OamAttr *oam; u8 x8; u8 x9; } UnkStruct_02120224;

extern UnkStruct_02120224 *data_02120224;
extern u8 data_020fd464[];
int func_020cda84(int a, int b);
int func_020cda5c(int a, int b);
void func_0208ca74(int a, int b, OamAttr *o);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void func_0207c268(void *task) {
    int frame;
    data_02120224->x9 = func_020cda84(data_02120224->x9 + 1, 0x28);
    frame = func_020cda5c(data_02120224->x9, 5) + 0x47;
    func_0208ca74(0, frame, data_02120224->oam);
    data_02120224->oam->attr2 = (data_02120224->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(data_02120224->oam, data_020fd464[data_02120224->x8]);
    data_02120224->oam->attr01 = (data_02120224->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
}

#pragma thumb reset
