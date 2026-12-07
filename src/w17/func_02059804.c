#include <nitro/types.h>

typedef struct {
    u8 b[4];
} UnkQuad_02059804;

typedef struct {
    u8 pad0[4];
    u8 name[0x20];
    UnkQuad_02059804 f24;
    UnkQuad_02059804 f28;
} UnkStruct_02059804;

typedef struct {
    u8 name[0x20];
    UnkQuad_02059804 f20;
    UnkQuad_02059804 f24;
} UnkSave_02059804;

s32 func_02058fa8(UnkStruct_02059804 *o, void **out, s32 *size);
void *func_020567ac(s32 a, s32 size, s32 b);
void func_020e1294(void *dst, const void *src, u32 n);

#pragma thumb on
s32 func_02059804(UnkStruct_02059804 *o, void **out, s32 *size) {
    void *sub;
    s32 subsz;
    s32 ret = 1;
    u8 *buf;
    UnkSave_02059804 *s;
    func_02058fa8(o, &sub, &subsz);
    buf = func_020567ac(1, subsz + 0x28, 0);
    if (buf == NULL) {
        *out = NULL;
        *size = 0;
        return ret;
    }
    func_020e1294(buf, sub, subsz);
    s = (UnkSave_02059804 *)(buf + subsz);
    func_020e1294(s->name, o->name, 0x20);
    {
        u8 *d = s->f20.b;
        u8 *src = o->f24.b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    {
        u8 *d = s->f24.b;
        u8 *src = o->f28.b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    *out = buf;
    *size = (u8 *)(s + 1) - buf;
    return 0;
}
#pragma thumb reset
