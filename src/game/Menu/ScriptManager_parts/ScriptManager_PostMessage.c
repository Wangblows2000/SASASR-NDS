#include <nitro/types.h>
#include "base.h"

typedef struct ScriptMessage ScriptMessage;
typedef struct ScriptVariant ScriptVariant;
typedef struct UnkCnt_0204b314 UnkCnt_0204b314;

struct ScriptVariant {
    /* 000 */ u32 value;
    /* 004 */ u32 type;  /* ScriptType */
};

typedef u32 StringKey;

struct ScriptMessage {
    /* 000 */ u32 wantsReply;
    /* 004 */ StringKey sender;
    /* 008 */ StringKey target;  /* 0 = every script, kept for one frame */
    /* 00c */ StringKey message;  /* 0 = free */
    /* 010 */ ScriptVariant value;
};

struct UnkCnt_0204b314 { u8 pad[0xc]; u32 n; };

#pragma thumb on
extern UnkCnt_0204b314 sScriptManager;
extern ScriptMessage sPostedMessages[];
void ScriptVariant_Assign(void *, void *);
BOOL ScriptManager_PostMessage(u32 a, u32 b, u32 c, void *v, u32 e) {
    sPostedMessages[sScriptManager.n].wantsReply = e;
    sPostedMessages[sScriptManager.n].sender = a;
    sPostedMessages[sScriptManager.n].target = b;
    sPostedMessages[sScriptManager.n].message = c;
    ScriptVariant_Assign(((u8 *)&sPostedMessages[sScriptManager.n].value), v);
    sScriptManager.n++;
    return TRUE;
}
#pragma thumb reset
