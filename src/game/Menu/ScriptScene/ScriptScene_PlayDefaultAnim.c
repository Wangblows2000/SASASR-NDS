#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c6e0;
typedef struct { const char *f0; } UnkArgs_0204c6e0;
typedef struct { u8 pad[0xc]; UnkArgs_0204c6e0 *fc; } UnkMsg_0204c6e0;
extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c6e0 *h, const char *s);
void FrontEndScene_PlayDefaultAnim(void *, UnkHash_0204c6e0);
void ScriptScene_PlayDefaultAnim(void *o, UnkMsg_0204c6e0 *m) {
    UnkHash_0204c6e0 h;
    h.v = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_PlayDefaultAnim(gFrontEndScene, h);
}
#pragma thumb reset
