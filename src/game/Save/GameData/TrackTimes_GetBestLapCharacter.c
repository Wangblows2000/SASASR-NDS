#include <nitro/types.h>

typedef struct { u16 val; u8 set; u8 cnt; } UnkEnt_020151cc;
typedef struct { u8 id; u8 pad; u16 val; } UnkDef_020ec314;
typedef struct { u8 cnt; u8 pad[3]; } UnkDefCnt_020ec315;

extern UnkDef_020ec314 kStaffLapTimes[];
extern UnkDefCnt_020ec315 data_020ec315[];

static inline int Lookup(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].id) {
            return data_020ec315[id].cnt;
        }
    }
    return 0;
}

#pragma thumb on

u8 TrackTimes_GetBestLapCharacter(UnkEnt_020151cc *o, u32 id)
{
    if (id < 0x18) {
        if (o[id].set) {
            return o[id].cnt;
        }
        return Lookup(id);
    }
    return 0;
}

#pragma thumb reset
