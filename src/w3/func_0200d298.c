// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;
typedef struct { char s[23]; } UnkStr23;

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    u8 pad18[0xc];
    s32 f24;
} UnkObj_0200d298;

typedef struct {
    void *vt;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkObj_0200d298 *obj;
} UnkStruct_0200d298;

extern char data_02103aa8[];
extern char data_02103abc[];
extern UnkStr23 data_02103ac4;

void func_020d680c(char *dst, const char *fmt, ...);
u32 func_0203b000(UnkHash *h, const char *s);
s32 func_020052e4(const char *path);
UnkObj_0200d298 *func_0203ec04(const char *s, UnkHash h, s32 n);
void func_0203d2dc(UnkObj_0200d298 *o, s32 n);

void func_0200d298(UnkStruct_0200d298 *p, s32 a, s32 c, s32 b) {
    UnkObj_0200d298 *o;
    p->f4 = a;
    p->fc = c;
    p->f8 = b;
    {
        char name[64] = {0};
        UnkHash h;
        char path[64];
        func_020d680c(name, data_02103aa8, p->f8);
        h.v = func_0203b000(&h, name);
        func_020d680c(path, data_02103abc, name);
        if (func_020052e4(path) == 0) {
            *(UnkStr23 *)name = data_02103ac4;
        }
        o = func_0203ec04(name, h, 2);
    }
    p->obj = o;
    o->x = 0x80000;
    o->y = 0x120000;
    p->obj->f24 = 1;
    if (p->f4 == 1) {
        p->obj->f24 = 0;
    }
    func_0203d2dc(p->obj, 0);
}

#pragma thumb reset
