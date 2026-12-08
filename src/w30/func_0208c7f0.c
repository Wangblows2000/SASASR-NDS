#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x220];
    u32 f220;
    u32 f224;
} UnkStruct_02120390;

typedef struct {
    u8 pad0[8];
    u32 *f8;
    u8 fc;
} UnkObj_0208c7f0;

extern UnkStruct_02120390 *data_02120390;
extern void func_0208dccc(UnkObj_0208c7f0 *o);
extern void func_0208cb60(u32 v, void *p);

void func_0208c7f0(UnkObj_0208c7f0 *o) {
    u32 *e = o->f8;
    s32 idx = 0;
    s32 i;
    for (i = 0; i < o->fc; i++) {
        *e = (*e & 0xc1fffcff) | 0x200;
        e += 2;
    }
    func_0208dccc(o);
    if ((u8 *)o >= (u8 *)&data_02120390[1]) {
        idx = 1;
    }
    func_0208cb60(data_02120390[idx].f224, o);
}

#pragma thumb reset
