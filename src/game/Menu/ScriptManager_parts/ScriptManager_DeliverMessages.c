#include <nitro/types.h>
#include "game/Menu/ScriptManager.h"
#include "engine/Script/ScriptVm.h"

typedef struct UnkCnt_0204b29c UnkCnt_0204b29c;

struct UnkCnt_0204b29c { u8 pad[0xc]; u32 n; };

#pragma thumb on
void ScriptManager_DeliverMessages(void) {
    u32 i;
    u32 j;
    i = 0;
    for (j = 0; j < (*(UnkCnt_0204b29c *)&sScriptManager).n; j++) {
        for (; i < 16; i++) {
            ScriptMessage *d = &sMessages[i];
            if (d->message == 0) {
                ScriptMessage *s = &sPostedMessages[j];
                d->wantsReply = s->wantsReply;
                d->sender = s->sender;
                d->message = s->message;
                d->target = s->target;
                ScriptVariant_Assign(((u8 *)&d->value), ((u8 *)&s->value));
                break;
            }
        }
        sPostedMessages[j].message = 0;
        ScriptVariant_Assign(((u8 *)&sPostedMessages[j].value), ((u8 *)&kScriptNil));
    }
    (*(UnkCnt_0204b29c *)&sScriptManager).n = 0;
}
#pragma thumb reset
