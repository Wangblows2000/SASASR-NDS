#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b314;
typedef struct { u8 pad[0xc]; u32 n; } UnkCnt_0204b314;
extern UnkCnt_0204b314 sScriptManager;
extern UnkEnt_0204b314 sPostedMessages[];
void ScriptVariant_Assign(void *, void *);
BOOL ScriptManager_PostMessage(u32 a, u32 b, u32 c, void *v, u32 e) {
    sPostedMessages[sScriptManager.n].f0 = e;
    sPostedMessages[sScriptManager.n].f4 = a;
    sPostedMessages[sScriptManager.n].f8 = b;
    sPostedMessages[sScriptManager.n].fc = c;
    ScriptVariant_Assign(sPostedMessages[sScriptManager.n].f10, v);
    sScriptManager.n++;
    return TRUE;
}
#pragma thumb reset
