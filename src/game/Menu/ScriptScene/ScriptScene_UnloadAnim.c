#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c638;
typedef struct { const char *f0; s32 f4; } UnkArgs_0204c638;
typedef struct { u8 pad[0xc]; UnkArgs_0204c638 *fc; } UnkMsg_0204c638;
extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c638 *h, const char *s);
void FrontEndScene_UnloadAnim(void *, UnkHash_0204c638, s32);
void ScriptScene_UnloadAnim(void *o, UnkMsg_0204c638 *m) {
    UnkHash_0204c638 h;
    h.v = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_UnloadAnim(gFrontEndScene, h, m->fc->f4);
}
#pragma thumb reset
