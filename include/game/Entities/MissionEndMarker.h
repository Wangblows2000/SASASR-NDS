#ifndef GAME_ENTITIES_MISSIONENDMARKER_H
#define GAME_ENTITIES_MISSIONENDMARKER_H

#include <nitro/types.h>
#include "base.h"
#include "game/Entities/Entity.h"
#include "game/Network/NetController.h"
#include "game/types.h"

typedef struct Entity Entity;
typedef struct MissionEndMarker MissionEndMarker;
typedef struct Obj_0201837c_MissionEndMarker_PostInit Obj_0201837c_MissionEndMarker_PostInit;
typedef struct PathLink PathLink;
typedef struct VecFx32 VecFx32;

struct MissionEndMarker {
    /* 000 */ Entity base;
    /* 050 */ u8 unk_50[20];
    /* 064 */ u16 pulseAngle;
    /* 066 */ u8 pad_66[0x2];
    /* 068 */ s32 pathNode;
    /* 06c */ VecFx32 upOffset;
    /* 078 */ VecFx32 basePos;
};

#ifdef __cplusplus
extern "C" {
#endif

extern PathLink kMissionEndMarkerTuning;
extern u8 MissionEndMarker_vtable[];
extern char data_02104750[];
extern char data_0210475c[];

s32 MissionEndMarker_dtor(u8 *p0);
s32 MissionEndMarker_deletingDtor(u8 *p0);
BOOL MissionEndMarker_Init(MissionEndMarker *p);
BOOL MissionEndMarker_PostInit(Obj_0201837c_MissionEndMarker_PostInit *o);
void MissionEndMarker_Update(MissionEndMarker *p);
void MissionEndMarker_GetTypeHash(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_MISSIONENDMARKER_H */
