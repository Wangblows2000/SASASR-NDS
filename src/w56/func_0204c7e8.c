#include <nitro/types.h>
#include "w56/vec.h"

typedef struct { u32 v; } UnkHash_0204c7e8;

typedef struct {
    const char *name;
    float x;
    float y;
    float z;
    u32 n;
} UnkArgs_0204c7e8;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0204c7e8 *args;
    s32 argc;
} UnkReq_0204c7e8;

extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c7e8 *h, const char *s);
void *func_020491a8(void *, UnkHash_0204c7e8);
void func_02049b40(void *o, fx32 x, fx32 y, fx32 z, u32 n);
fx32 func_020ce1a4(fx32 a, fx32 b);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

#pragma thumb on
void func_0204c7e8(void *self, UnkReq_0204c7e8 *req) {
    UnkHash_0204c7e8 h;
    void *obj;
    h.v = func_0203b000(&h, req->args->name);
    obj = func_020491a8(data_02118470, h);
    if (obj != 0) {
        fx32 x = func_020ce1a4(W56_F2FX(req->args->x), 0x47);
        fx32 y = func_020ce1a4(W56_F2FX(req->args->y), 0x47);
        fx32 z = func_020ce1a4(W56_F2FX(req->args->z), 0x47);
        if (req->argc > 4) {
            func_02049b40(obj, x, y, z, req->args->n);
        } else {
            func_02049b40(obj, x, y, z, 0);
        }
    }
}
#pragma thumb reset
