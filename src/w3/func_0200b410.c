// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// func_0200b410 main 0x0200b410: diff 59 bytes, 37 insns, 108/104 bytes, cc 2.0/sp2p3, from src/w3/func_0200b410.c 2026-12-07T20:14:41
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021037a4[];
extern char data_021037d0[];

typedef struct { u32 v; } UnkHash;

typedef struct UnkObj_0200b410 {
    void (**vt)();
    u8 pad4[0xc];
    s32 a;
    s32 b;
    u8 pad18[0xc];
    u32 f24;
} UnkObj_0200b410;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u32 f8;
    s32 a;
    s32 b;
    UnkObj_0200b410 *obj;
    void *items[20];
} UnkStruct_0200b410;

u32 func_0203b000(UnkHash *h, const char *s);
UnkObj_0200b410 *func_0203ec04(const char *s, UnkHash h, s32 n);
void func_0203d2dc(UnkObj_0200b410 *o, s32 n);
void func_0200b670(UnkStruct_0200b410 *p);

UnkStruct_0200b410 *func_0200b410(UnkStruct_0200b410 *p, s32 a, s32 b) {
    UnkHash h;
    UnkObj_0200b410 *o;
    s32 i;
    const char *name;
    p->vt = data_021037a4;
    name = data_021037d0;
    h.v = func_0203b000(&h, name);
    o = func_0203ec04(name, h, 1);
    p->obj = o;
    o->a = a;
    o->b = b;
    func_0203d2dc(p->obj, 0);
    p->obj->vt[6](p->obj, 0);
    p->obj->f24 = 0;
    for (i = 0; i < 20; i++) {
        p->items[i] = NULL;
    }
    p->a = a;
    p->b = b;
    p->f8 = 0;
    p->f7 = 0;
    func_0200b670(p);
    return p;
}

#pragma thumb reset
