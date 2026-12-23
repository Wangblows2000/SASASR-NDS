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

extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c700 *h, const char *s);
void *FrontEndScene_FindModel(void *, UnkHash_0204c700);
void FrontEndModel_MoveTo(void *o, W56Vec *p, u32 n);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void ScriptScene_MoveModelTo(void *self, UnkReq_0204c700 *req) {
    UnkHash_0204c700 h;
    W56Vec v;
    void *obj;
    h.v = NameHash_FromString(&h, req->args->name);
    obj = FrontEndScene_FindModel(gFrontEndScene, h);
    if (obj != 0) {
        UnkArgs_0204c700 *a = req->args;
        w56_vset(&v, W56_F2FX(a->x), W56_F2FX(a->y), W56_F2FX(a->z));
        if (req->argc > 4) {
            FrontEndModel_MoveTo(obj, &v, req->args->n);
        } else {
            FrontEndModel_MoveTo(obj, &v, 0);
        }
    }
}
#pragma thumb reset
