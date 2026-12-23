#include <nitro/types.h>

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
s32 NetLink_GetState(void *);
s32 DWC_GetMatchState(void);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_GetMatchState(void *unused, u8 *o)
{
    if (NetManager_GetLinkType(data_027e018c) == 3) {
        if (NetLink_GetState(NetManager_GetWfcLink(data_027e018c)) == 6 &&
            ((u8 *)NetManager_GetWfcLink(data_027e018c))[0x31b6] == 0) {
            ScriptVariant_SetInt(o + 0x14, DWC_GetMatchState());
            return;
        }
        ScriptVariant_SetInt(o + 0x14, 0);
    }
}
#pragma thumb reset
