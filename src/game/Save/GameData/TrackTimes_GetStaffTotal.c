#include <nitro/types.h>
typedef struct { u8 id; u8 pad; u16 val; } UnkStruct_020ec314;
extern UnkStruct_020ec314 kStaffLapTimes[];

static inline u16 lookup(u32 id) {
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (id == kStaffLapTimes[i].id) {
            return kStaffLapTimes[id].val;
        }
    }
    return 0;
}

#pragma thumb on
int TrackTimes_GetStaffTotal(int unused, u32 id) {
    if (id < 0x18) {
        return (lookup(id) * 300) / 100;
    }
    return 0;
}
#pragma thumb reset
