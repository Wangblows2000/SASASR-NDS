#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c9c8;
typedef struct { const char *f0; float f4; s32 f8; } UnkArgs_0204c9c8;
typedef struct { u8 pad[0xc]; UnkArgs_0204c9c8 *fc; } UnkMsg_0204c9c8;
extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c9c8 *h, const char *s);
void *func_020491a8(void *, UnkHash_0204c9c8);
s32 func_020ce1a4(fx32, s32);
void func_02049d58(void *, s32, s32);
void func_0204c9c8(void *o, UnkMsg_0204c9c8 *m) {
    UnkHash_0204c9c8 h;
    void *p;
    h.v = func_0203b000(&h, m->fc->f0);
    p = func_020491a8(data_02118470, h);
    if (p != NULL) {
        UnkArgs_0204c9c8 *a = m->fc;
        s32 v = func_020ce1a4((fx32)(a->f4 > 0 ? a->f4 * 4096.0f + 0.5f : a->f4 * 4096.0f - 0.5f), 0x47);
        func_02049d58(p, v, m->fc->f8);
    }
}
#pragma thumb reset
