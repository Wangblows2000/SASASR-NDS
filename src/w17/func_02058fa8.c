#include <nitro/types.h>

typedef struct {
    u8 b[4];
} UnkQuad_02058fa8;

typedef struct {
    u8 pad0[4];
    u8 name[0x20];
    UnkQuad_02058fa8 f24;
    UnkQuad_02058fa8 f28;
} UnkStruct_02058fa8;

typedef struct {
    u8 name[0x20];
    UnkQuad_02058fa8 f20;
    UnkQuad_02058fa8 f24;
} UnkSave_02058fa8;

void *func_020567ac(s32 a, s32 size, s32 b);
void func_020e1294(void *dst, const void *src, u32 n);

#pragma thumb on
s32 func_02058fa8(UnkStruct_02058fa8 *o, void **out, s32 *size) {
    UnkSave_02058fa8 *buf = func_020567ac(1, 0x28, 0);
    if (buf == NULL) {
        *out = NULL;
        *size = 0;
        return 1;
    }
    func_020e1294(buf, o->name, 0x20);
    {
        u8 *d = buf->f20.b;
        u8 *src = o->f24.b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    {
        u8 *d = buf->f24.b;
        u8 *src = o->f28.b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }

    *out = buf;
    *size = 0x28;
    return 0;
}
#pragma thumb reset
