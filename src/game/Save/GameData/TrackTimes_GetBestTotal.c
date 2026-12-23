#include <nitro/types.h>

typedef struct { u16 val; u8 set; u8 cnt; } UnkEnt_02015260;
typedef struct { u8 pad0[0x60]; UnkEnt_02015260 tab[0x18]; } UnkObj_02015260;
typedef struct { u8 id; u8 pad; u16 val; } UnkDef_020ec314;
typedef struct { u16 val; u8 pad[2]; } UnkDefVal_020ec316;

extern UnkDef_020ec314 kStaffLapTimes[];
extern UnkDefVal_020ec316 data_020ec316[];

static inline u16 Lookup(u32 id)
{
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].id) {
            return data_020ec316[id].val;
        }
    }
    return 0;
}

static inline int Scaled(u32 id)
{
    if (id < 0x18) {
        return (Lookup(id) * 300) / 100;
    }
    return 0;
}

#pragma thumb on

int TrackTimes_GetBestTotal(UnkObj_02015260 *o, u32 id)
{
    if (id < 0x18) {
        if (o->tab[id].set) {
            return o->tab[id].val;
        }
        return Scaled(id);
    }
    return 0;
}

#pragma thumb reset
