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

void OS_SPrintf(char *dst, const char *fmt, ...);
u32 NameHash_FromString(UnkHash *h, const char *s);
s32 FileSystem_Exists(const char *path);
UnkObj_0200d298 *Sprite_Load(const char *s, UnkHash h, s32 n);
void Sprite_SetCell(UnkObj_0200d298 *o, s32 n);

void MinimapItem_Init(UnkStruct_0200d298 *p, s32 a, s32 c, s32 b) {
    UnkObj_0200d298 *o;
    p->f4 = a;
    p->fc = c;
    p->f8 = b;
    {
        char name[64] = {0};
        UnkHash h;
        char path[64];
        OS_SPrintf(name, data_02103aa8, p->f8);
        h.v = NameHash_FromString(&h, name);
        OS_SPrintf(path, data_02103abc, name);
        if (FileSystem_Exists(path) == 0) {
            *(UnkStr23 *)name = data_02103ac4;
        }
        o = Sprite_Load(name, h, 2);
    }
    p->obj = o;
    o->x = 0x80000;
    o->y = 0x120000;
    p->obj->f24 = 1;
    if (p->f4 == 1) {
        p->obj->f24 = 0;
    }
    Sprite_SetCell(p->obj, 0);
}

#pragma thumb reset
