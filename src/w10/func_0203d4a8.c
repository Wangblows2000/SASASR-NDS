#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkArg_0203d4a8;

typedef struct {
    UnkArg_0203d4a8 *f0;
    void *f4;
    u8 f8[0x58];
    void *f60;
} UnkStruct_0203d4a8;

void func_020c10f0(void *, void **);
void *func_020c11ac(void *, int);
void func_020c1ec0(void *, void *, void *);

UnkStruct_0203d4a8 *func_0203d4a8(UnkStruct_0203d4a8 *p, void *b, UnkArg_0203d4a8 *c) {
    p->f0 = c;
    p->f4 = NULL;
    func_020c10f0(b, &p->f4);
    func_020c1ec0(p->f8, func_020c11ac(p->f4, 0), c->f10);
    p->f60 = b;
    return p;
}

#pragma thumb reset
