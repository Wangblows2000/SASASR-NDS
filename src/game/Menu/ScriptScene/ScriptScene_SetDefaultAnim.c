#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c660;
typedef struct { const char *f0; s32 f4; } UnkArgs_0204c660;
typedef struct { u8 pad[0xc]; UnkArgs_0204c660 *fc; } UnkMsg_0204c660;
extern void *gFrontEndScene;
u32 NameHash_FromString(UnkHash_0204c660 *h, const char *s);
void FrontEndScene_SetDefaultAnim(void *, UnkHash_0204c660, s32);
void ScriptScene_SetDefaultAnim(void *o, UnkMsg_0204c660 *m) {
    UnkHash_0204c660 h;
    h.v = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_SetDefaultAnim(gFrontEndScene, h, m->fc->f4);
}
#pragma thumb reset
