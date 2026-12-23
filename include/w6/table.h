#ifndef W6_TABLE_H
#define W6_TABLE_H
#include <nitro/types.h>
#include <w6/slots.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Layout used by RaceResults_ctor / RaceResults_Reset / RaceResults_NextRace. */
typedef struct UnkEntry_0201fc08 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 f10;
    u8 f11[11];
    s32 f1c;
} UnkEntry_0201fc08;

typedef struct UnkGroup_0201fc08 {
    u32 f0;
    UnkEntry_0201fc08 e[6];
} UnkGroup_0201fc08;

typedef struct UnkStruct_0201fc08 {
    UnkSlots_0201f754 slots;
    UnkGroup_0201fc08 g[4];
    u32 f334;
    u32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
    u32 f348;
    u8 f34c;
    u8 f34d;
    u8 f34e;
} UnkStruct_0201fc08;

#ifdef __cplusplus
}
#endif
#endif
