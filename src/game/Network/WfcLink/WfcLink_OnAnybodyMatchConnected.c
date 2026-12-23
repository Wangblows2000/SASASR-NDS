#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkG_02044a20;

extern UnkG_02044a20 sWfcLinkState;
s32 WfcLink_HandleAnybodyMatchConnected(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

s32 WfcLink_OnAnybodyMatchConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return WfcLink_HandleAnybodyMatchConnected(sWfcLinkState.f4, a, b, c, d, e, f);
}

#pragma thumb reset
