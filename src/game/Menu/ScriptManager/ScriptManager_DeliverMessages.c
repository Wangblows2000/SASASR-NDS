#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b29c;
typedef struct { u8 pad[0xc]; u32 n; } UnkCnt_0204b29c;
extern UnkCnt_0204b29c sScriptManager;
extern UnkEnt_0204b29c sPostedMessages[];
extern UnkEnt_0204b29c sMessages[];
extern u8 kScriptNil[];
void ScriptVariant_Assign(void *, void *);
void ScriptManager_DeliverMessages(void) {
    u32 i;
    u32 j;
    i = 0;
    for (j = 0; j < sScriptManager.n; j++) {
        for (; i < 16; i++) {
            UnkEnt_0204b29c *d = &sMessages[i];
            if (d->fc == 0) {
                UnkEnt_0204b29c *s = &sPostedMessages[j];
                d->f0 = s->f0;
                d->f4 = s->f4;
                d->fc = s->fc;
                d->f8 = s->f8;
                ScriptVariant_Assign(d->f10, s->f10);
                break;
            }
        }
        sPostedMessages[j].fc = 0;
        ScriptVariant_Assign(sPostedMessages[j].f10, kScriptNil);
    }
    sScriptManager.n = 0;
}
#pragma thumb reset
