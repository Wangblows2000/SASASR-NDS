#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
    u8 pad28[3];
    u8 f2b;
} UnkObj_0200b0f8;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    UnkObj_0200b0f8 *objs[4];
    s32 f3c;
} UnkStruct_0200b0f8;

extern u8 HudRainbow_vtable[];
extern char data_02103794[];
void sprintf(char *buf, const char *fmt, ...);
u32 NameHash_FromString(u32 *p, const char *name);
UnkObj_0200b0f8 *Sprite_Load(const char *name, u32 b, s32 c);
void Sprite_SetCell(UnkObj_0200b0f8 *o, s32 a);

static inline void SetXY(UnkObj_0200b0f8 *o, s32 x, s32 y) {
    o->f10 = x;
    o->f14 = y;
}

static inline void Init2(void *sv, s32 i) { UnkStruct_0200b0f8 *s = (UnkStruct_0200b0f8 *)sv; SetXY(s->objs[i], 0, 0); s->objs[i]->f24 = 1; s->objs[i]->f2b = 1; }
#pragma thumb on
UnkStruct_0200b0f8 *HudRainbow_ctor(UnkStruct_0200b0f8 *s, s32 a1) {
    s32 i;
    u32 v;
    char buf[32];
    s->vt = HudRainbow_vtable;
    for (i = 0; i < 4; i++) {
        sprintf(buf, data_02103794, a1);
        v = NameHash_FromString(&v, buf);
        s->objs[i] = Sprite_Load(buf, v, 1);
        Sprite_SetCell(s->objs[i], 0);
        Init2(s, i);
    }
    s->f7 = 0;
    s->f8 = 0;
    s->f3c = 0;
    return s;
}
#pragma thumb reset
