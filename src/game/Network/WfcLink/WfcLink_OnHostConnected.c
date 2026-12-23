#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkG_02044b04;

extern UnkG_02044b04 sWfcLinkState;
s32 WfcLink_HandleHostConnected(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

s32 WfcLink_OnHostConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return WfcLink_HandleHostConnected(sWfcLinkState.f4, a, b, c, d, e, f);
}

#pragma thumb reset
