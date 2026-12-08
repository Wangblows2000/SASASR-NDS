#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { OamAttr *oam; void *task; u8 x8; } UnkStruct_02120278;
typedef struct { u8 x0; u8 x1; u8 x2; u8 x3; } UnkStruct_020fd4fc;

extern UnkStruct_02120278 *data_02120278;
extern UnkStruct_020fd4fc data_020fd4fc[];
void *func_0208d638(u32 size, int align);
OamAttr *func_0208cac0(int a, int b);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207cc10(void *task);

void func_0207cb70(int idx) {
    if (data_02120278 == NULL) {
        data_02120278 = func_0208d638(0xc, 4);
        data_02120278->x8 = idx;
        data_02120278->oam = func_0208cac0(0, data_020fd4fc[idx].x0);
        data_02120278->oam->attr01 = (data_02120278->oam->attr01 & 0xfe00ff00) | 0x00e50026;
        data_02120278->oam->attr2 = (data_02120278->oam->attr2 & ~0xc00) | (2 << 10);
        data_02120278->task = func_0208e360(0, func_0207cc10, 0, 0x78);
    }
}

#pragma thumb reset
