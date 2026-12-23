#include <nitro/types.h>

typedef struct { u16 val; u8 set; u8 cnt; } UnkEnt_02015180;
typedef struct { u8 id; u8 pad; u16 val; } UnkDef_020ec314;
typedef struct { u16 val; u8 pad[2]; } UnkDefVal_020ec316;

extern UnkDef_020ec314 kStaffLapTimes[];
extern UnkDefVal_020ec316 data_020ec316[];

static inline int Lookup(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].id) {
            return data_020ec316[id].val;
        }
    }
    return 0;
}

#pragma thumb on

u16 TrackTimes_GetBestLap(UnkEnt_02015180 *o, u32 id)
{
    if (id < 0x18) {
        if (o[id].set) {
            return o[id].val;
        }
        return Lookup(id);
    }
    return 0;
}

#pragma thumb reset
