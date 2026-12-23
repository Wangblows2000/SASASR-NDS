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

extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c7e8 *h, const char *s);
void *FrontEndScene_FindModel(void *, UnkHash_0204c7e8);
void FrontEndModel_RotateTo(void *o, fx32 x, fx32 y, fx32 z, u32 n);
fx32 FX_Mul(fx32 a, fx32 b);

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

#pragma thumb on
void ScriptScene_RotateModelTo(void *self, UnkReq_0204c7e8 *req) {
    UnkHash_0204c7e8 h;
    void *obj;
    h.v = NameHash_FromString(&h, req->args->name);
    obj = FrontEndScene_FindModel(gFrontEndScene, h);
    if (obj != 0) {
        fx32 x = FX_Mul(W56_F2FX(req->args->x), 0x47);
        fx32 y = FX_Mul(W56_F2FX(req->args->y), 0x47);
        fx32 z = FX_Mul(W56_F2FX(req->args->z), 0x47);
        if (req->argc > 4) {
            FrontEndModel_RotateTo(obj, x, y, z, req->args->n);
        } else {
            FrontEndModel_RotateTo(obj, x, y, z, 0);
        }
    }
}
#pragma thumb reset
