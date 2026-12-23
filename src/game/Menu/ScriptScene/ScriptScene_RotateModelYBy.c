#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c9c8;
typedef struct { const char *f0; float f4; s32 f8; } UnkArgs_0204c9c8;
typedef struct { u8 pad[0xc]; UnkArgs_0204c9c8 *fc; } UnkMsg_0204c9c8;
extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c9c8 *h, const char *s);
void *FrontEndScene_FindModel(void *, UnkHash_0204c9c8);
s32 FX_Mul(fx32, s32);
void FrontEndModel_RotateYBy(void *, s32, s32);
void ScriptScene_RotateModelYBy(void *o, UnkMsg_0204c9c8 *m) {
    UnkHash_0204c9c8 h;
    void *p;
    h.v = NameHash_FromString(&h, m->fc->f0);
    p = FrontEndScene_FindModel(gFrontEndScene, h);
    if (p != NULL) {
        UnkArgs_0204c9c8 *a = m->fc;
        s32 v = FX_Mul((fx32)(a->f4 > 0 ? a->f4 * 4096.0f + 0.5f : a->f4 * 4096.0f - 0.5f), 0x47);
        FrontEndModel_RotateYBy(p, v, m->fc->f8);
    }
}
#pragma thumb reset
