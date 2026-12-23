#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0204f808 {
    u8 pad[0x31b6];
    u8 f31b6;
} UnkStruct_0204f808;

typedef struct UnkObj_0204f808 {
    u8 pad[0x14];
    u8 f14[4];
} UnkObj_0204f808;

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *m);
UnkStruct_0204f808 *NetManager_GetWfcLink(void *m);
void ScriptVariant_SetInt(void *p, u8 v);

void ScriptNet_HasWfcFailed(void *p0, UnkObj_0204f808 *p1) {
    if (NetManager_GetLinkType(data_027e018c) == 3) {
        u8 v = NetManager_GetWfcLink(data_027e018c)->f31b6;
        ScriptVariant_SetInt(p1->f14, v);
    }
}

#pragma thumb reset
