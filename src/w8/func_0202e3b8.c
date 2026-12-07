#include <nitro/types.h>

typedef struct {
    s32 f0;
    void *f4;
} UnkEnt_0202e3b8;

typedef struct {
    UnkEnt_0202e3b8 tab[32];
    u8 pad100[0x118 - 0x100];
    u8 f118;
    u8 f119;
} UnkStruct_0202e3b8;

typedef struct {
    s32 f0;
    void **f4;
} UnkGlob_0202e3b8;

extern void *data_021145c4;
extern UnkGlob_0202e3b8 data_02114eb0;

void func_0202fc24(UnkStruct_0202e3b8 *);
void func_020051b0(void *, void *);
void func_02038350(void *);

#pragma thumb on
UnkStruct_0202e3b8 *func_0202e3b8(UnkStruct_0202e3b8 *o)
{
    s32 i;
    if (o->f118 != 0) {
        func_0202fc24(o);
    }
    for (i = 0; i < 32; i++) {
        if (o->tab[i].f4 != NULL) {
            func_020051b0(data_021145c4, o->tab[i].f4);
        }
    }
    if (o->f119 != 0) {
        for (i = 0; i < 8; i++) {
            func_02038350(data_02114eb0.f4[i]);
        }
        func_02038350(data_02114eb0.f4);
        data_02114eb0.f4 = NULL;
    }
    return o;
}
#pragma thumb reset
