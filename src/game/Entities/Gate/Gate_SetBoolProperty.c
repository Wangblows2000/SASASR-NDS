#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_02017154;
typedef struct { u32 pad0[0x11]; u32 f44; } UnkTab_021041d0;
typedef struct { u8 pad0[0x58]; u8 f58; } UnkObj_02017154;

extern UnkTab_021041d0 sGateTuning;

#pragma thumb on

void Gate_SetBoolProperty(UnkObj_02017154 *o, UnkHash_02017154 h, u8 v)
{
    if (h.v == sGateTuning.f44) {
        o->f58 = v;
    }
}

#pragma thumb reset
