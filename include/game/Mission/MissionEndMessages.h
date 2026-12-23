#ifndef GAME_MISSION_MISSIONENDMESSAGES_H
#define GAME_MISSION_MISSIONENDMESSAGES_H

#include <nitro/types.h>
#include "base.h"
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct MissionEliminatorMode MissionEliminatorMode;
typedef struct MissionEndMessages MissionEndMessages;
typedef struct MissionMode MissionMode;
typedef struct Racer Racer;
typedef struct Statics_020ea754 Statics_020ea754;

struct MissionEliminatorMode {
    /* 000 */ MissionMode base;
    /* 214 */ s32 framesInFirst;
};

struct MissionEndMessages {
    /* 000 */ Racer *racer;
    /* 004 */ s32 framesLeft;  /* 0xf0; fade at 60, race left at 0 */
};

struct Statics_020ea754 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ea754 sAngleConstants_MissionEndMessages;
extern u32 kMissionPlaceTextures[];

void MissionEndMessages_ctor(u8 *p0);
void MissionEndMessages_dtor(void);
void MissionEndMessages_PlayResult(s32 *p, s32 a, s32 b);
void MissionEndMessages_ShowPlace(void *self, s32 n);
void MissionEndMessages_ShowTimeUp(void);
void MissionEndMessages_ShowFinish(void);
void MissionEndMessages_Update(MissionEndMessages *p, s32 flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MISSION_MISSIONENDMESSAGES_H */
