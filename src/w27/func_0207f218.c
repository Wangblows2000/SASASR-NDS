#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x60];
    void *f60;
} UnkStruct_021202ac;

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *f8;
} UnkObj_0207f218;

extern UnkStruct_021202ac *data_021202ac;
UnkObj_0207f218 *func_0208cb98(void *p);
u8 *func_0208c4dc(void *p, u32 *out, u32 n);

UnkObj_0207f218 *func_0207f218(void *src) {
    u32 size;
    UnkObj_0207f218 *obj = func_0208cb98(data_021202ac->f60);
    u8 *h = func_0208c4dc(src, &size, 4);
    u8 *b;
    obj->f8 = h;
    b = h + 0x20;
    obj->f0 = b + 0x10;
    obj->f4 = b + *(u32 *)(b + 4) + 8;
    return obj;
}

#pragma thumb reset
