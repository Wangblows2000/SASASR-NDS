#include <nitro/types.h>

typedef struct { u8 pad0[0x358]; s64 f358; } UnkInner_02016684;
typedef struct { u32 f0; UnkInner_02016684 *f4; } UnkObj_02016684;

#pragma thumb on

s64 FriendRosterAdapter_GetFriendKey(UnkObj_02016684 *o)
{
    return o->f4->f358;
}

#pragma thumb reset
