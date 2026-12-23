#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    float x;
    float y;
    float z;
    float w;
} UnkArgs_0204ca38;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0204ca38 *args;
    s32 argc;
} UnkReq_0204ca38;

extern void *gFrontEndScene;
void FrontEndScene_MoveCamera(void *o, W56Vec *p, fx32 w);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void ScriptScene_MoveCamera(void *self, UnkReq_0204ca38 *req) {
    W56Vec v;
    {
        UnkArgs_0204ca38 *a = req->args;
        fx32 z = W56_F2FX(a->z);
        fx32 y = W56_F2FX(a->y);
        UnkArgs_0204ca38 *b = *(UnkArgs_0204ca38 *volatile *)&req->args;
        w56_vset(&v, W56_F2FX(b->x), y, z);
    }
    if (req->argc > 3) {
        FrontEndScene_MoveCamera(gFrontEndScene, &v, W56_F2FX(req->args->w));
    } else {
        FrontEndScene_MoveCamera(gFrontEndScene, &v, 0);
    }
}
#pragma thumb reset
