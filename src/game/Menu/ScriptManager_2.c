#include <nitro/types.h>
#include "game/Menu/ScriptManager.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Script/ScriptThread.h"
#include "engine/Script/ScriptVm.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct UnkEnt_0204ba3c UnkEnt_0204ba3c;
typedef struct UnkG_0204ba3c UnkG_0204ba3c;

struct UnkEnt_0204ba3c { s32 f0; s32 f4; s32 f8; s32 fc; };

struct UnkG_0204ba3c { u8 pad[0x50]; s32 f50; s32 f54; };

#pragma thumb on
void ScriptManager_UnloadAssets(s32 x) {
    s32 i;
    if ((x == 3 || x == (*(UnkG_0204ba3c *)&sScriptManager).f50) && (*(UnkG_0204ba3c *)&sScriptManager).f54 != 0) {
        if (UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)(*(UnkG_0204ba3c *)&sScriptManager).f54)) {
            for (i = 0; i < 1; i++) {
                UnkEnt_0204ba3c *e = &((UnkEnt_0204ba3c *)&sScriptAsset)[i];
                UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)&e->fc);
                e->fc = 0;
                e->f0 = 0;
                e->f4 = 0;
                e->f8 = 0;
            }
        }
    }
}

ScriptSlot *ScriptSlot_ctor(ScriptSlot *o) {
    ScriptThread *s = &o->thread;
    ScriptThread_ctor((u8 *)s);
    s->waitFrames = 0;
    s->unk_30 = 1;
    o->reply.value = 0;
    o->reply.type = 0;
    return o;
}

s32 ScriptThread_dtor(s32 p0) {
    ((s32 (*)())ScriptVm_dtorBase)();
    return (s32)p0;
}

s32 ScriptSlot_dtor(s32 p0) {
    ScriptVariant_dtor((s32)((u8 *)p0 + 0x40));
    ScriptThread_dtorMember((s32)((u8 *)p0 + 0x8));
    return (s32)p0;
}

void ScriptManager_DestroySlots(void) {
    __cxa_vec_cleanup(sScriptSlots, 6, 0x48, (ArrCtor)(u32)ScriptSlot_dtor);
}

void ScriptManager_DestroyPostedMessages(void) {
    __cxa_vec_cleanup((char *)sPostedMessages, 0x10, 0x18, (ArrCtor)(u32)ScriptMessage_dtor);
}

s32 ScriptMessage_dtor(s32 p0) {
    ScriptVariant_dtor((s32)((u8 *)p0 + 0x10));
    return (s32)p0;
}

void ScriptManager_DestroyMessages(void) {
    __cxa_vec_cleanup((char *)sMessages, 0x10, 0x18, (ArrCtor)(u32)ScriptMessage_dtor);
}

#pragma thumb reset

