#include <nitro/types.h>
#include "w56/vec.h"

typedef struct { u32 v; } UnkHash_0204c700;

typedef struct {
    const char *name;
    float x;
    float y;
    float z;
    u32 n;
} UnkArgs_0204c700;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0204c700 *args;
    s32 argc;
} UnkReq_0204c700;

extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c700 *h, const char *s);
void *func_020491a8(void *, UnkHash_0204c700);
void func_02049a78(void *o, W56Vec *p, u32 n);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void func_0204c700(void *self, UnkReq_0204c700 *req) {
    UnkHash_0204c700 h;
    W56Vec v;
    void *obj;
    h.v = func_0203b000(&h, req->args->name);
    obj = func_020491a8(data_02118470, h);
    if (obj != 0) {
        UnkArgs_0204c700 *a = req->args;
        w56_vset(&v, W56_F2FX(a->x), W56_F2FX(a->y), W56_F2FX(a->z));
        if (req->argc > 4) {
            func_02049a78(obj, &v, req->args->n);
        } else {
            func_02049a78(obj, &v, 0);
        }
    }
}
#pragma thumb reset
