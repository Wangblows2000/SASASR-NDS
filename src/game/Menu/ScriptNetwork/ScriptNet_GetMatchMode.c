#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0204f714 {
    u8 pad[0x31a8];
    u32 f31a8;
} UnkStruct_0204f714;

typedef struct UnkObj_0204f714 {
    u8 pad[0x14];
    u8 f14[4];
} UnkObj_0204f714;

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *m);
UnkStruct_0204f714 *NetManager_GetWfcLink(void *m);
void ScriptVariant_SetInt(void *p, u32 v);

void ScriptNet_GetMatchMode(void *p0, UnkObj_0204f714 *p1) {
    if (NetManager_GetLinkType(data_027e018c) == 3) {
        u32 v = NetManager_GetWfcLink(data_027e018c)->f31a8;
        ScriptVariant_SetInt(p1->f14, v);
    }
}

#pragma thumb reset
