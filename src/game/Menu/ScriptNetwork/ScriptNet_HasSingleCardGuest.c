#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_02051664;

extern void *data_027e018c;
void *NetManager_GetMultibootParent(void *);
void *MultibootParent_GetChildInfo(void *, s32);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_HasSingleCardGuest(void *unused, UnkReq_02051664 *o)
{
    void *r = 0;
    if (NetManager_GetMultibootParent(data_027e018c) != 0)
        r = MultibootParent_GetChildInfo(NetManager_GetMultibootParent(data_027e018c), 1);
    ScriptVariant_SetInt(o->f14, r != 0);
}
#pragma thumb reset
