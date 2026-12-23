#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    float x;
    float y;
    float z;
    float w;
} UnkArgs_0204cb3c;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0204cb3c *args;
    s32 argc;
} UnkReq_0204cb3c;

extern void *gFrontEndScene;
void FrontEndScene_MoveCameraTarget(void *, W56Vec *, fx32);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void ScriptScene_MoveCameraTarget(void *self, UnkReq_0204cb3c *req) {
    W56Vec v;
    {
        UnkArgs_0204cb3c *a = req->args;
        fx32 z = W56_F2FX(a->z);
        fx32 y = W56_F2FX(a->y);
        UnkArgs_0204cb3c *b = *(UnkArgs_0204cb3c *volatile *)&req->args;
        w56_vset(&v, W56_F2FX(b->x), y, z);
    }
    if (req->argc > 3) {
        FrontEndScene_MoveCameraTarget(gFrontEndScene, &v, W56_F2FX(req->args->w));
    } else {
        FrontEndScene_MoveCameraTarget(gFrontEndScene, &v, 0);
    }
}
#pragma thumb reset
