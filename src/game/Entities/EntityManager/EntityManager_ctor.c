#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

typedef struct {
    s32 id;
    u32 f4;
    u32 f8;
} UnkEntry_0200f130;

typedef struct {
    UnkHash name;
    UnkEntry_0200f130 entries[48];
    u32 f244;
    u8 pad248[0x400];
    u32 f648;
    u8 f64c;
} UnkStruct_0200f130;

extern char data_02103f44[];

u32 NameHash_FromString(UnkHash *h, const char *s);

UnkStruct_0200f130 *EntityManager_ctor(UnkStruct_0200f130 *p) {
    UnkHash tmp;
    UnkEntry_0200f130 *e;
    p->name.v = NameHash_FromString(&tmp, data_02103f44);
    e = p->entries;
    do {
        e->id = -1;
        e++;
    } while (e < p->entries + 48);
    p->f244 = 0;
    p->f648 = 0;
    p->f64c = 0;
    return p;
}

#pragma thumb reset
