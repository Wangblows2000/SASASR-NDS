#include <nitro/types.h>

typedef struct {
    u8 pad0[0xcc];
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[4];
    s32 fe0;
} UnkStruct_020575d8;

typedef struct {
    u8 pad0[0xc];
    void *fc;
    u8 pad10[0x1c];
    void *f2c;
} UnkStruct_02109308;

extern UnkStruct_02109308 data_02109308;
void func_02056220(void *p);
void func_02056264(void *p, void *q);
void func_020566a8(void *p);
void func_020566e0(void *p);

#pragma thumb on
s32 func_020575d8(UnkStruct_020575d8 *o) {
    UnkStruct_02109308 *g;
    if (o->fd4 == NULL) {
        return 1;
    }
    if (o->fe0 != 1) {
        return 1;
    }
    func_02056220(o->fd4);
    func_02056264(o->fd4, o->fd8);
    func_02056220(o->fcc);
    func_02056264(o->fcc, o->fd0);
    g = &data_02109308;
    func_020566a8(g->fc);
    func_020566e0(g->f2c);
    o->fe0 = 2;
    return 0;
}
#pragma thumb reset
