#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c6b4;
typedef struct { const char *f0; s32 f4; } UnkArgs_0204c6b4;
typedef struct { u8 pad[0xc]; UnkArgs_0204c6b4 *fc; } UnkMsg_0204c6b4;
extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c6b4 *h, const char *s);
void FrontEndScene_PlayAnim(void *, UnkHash_0204c6b4, s32, s32);
void ScriptScene_PlayAnimLooped(void *o, UnkMsg_0204c6b4 *m) {
    UnkHash_0204c6b4 h;
    h.v = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_PlayAnim(gFrontEndScene, h, m->fc->f4, 1);
}
#pragma thumb reset
