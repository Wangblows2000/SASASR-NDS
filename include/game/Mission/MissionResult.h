#ifndef GAME_MISSION_MISSIONRESULT_H
#define GAME_MISSION_MISSIONRESULT_H

#include <nitro/types.h>
#include "base.h"
#include "game/Race/GameMode.h"

typedef struct MissionMode MissionMode;
typedef struct MissionRaceMode MissionRaceMode;
typedef struct MissionResult MissionResult;

typedef enum MissionResultKey {
    MISSION_RESULT_INDEX = 1226989565,
    MISSION_RESULT_DISTANCE = 416977685,
    MISSION_RESULT_STARS = 2367727984,
    MISSION_RESULT_RACER = 3970932767,
    MISSION_RESULT_SUCCESS = 1720374110,
    MISSION_RESULT_QUIT = 4247193889,
    MISSION_RESULT_STAR_BONUS_VALUE = 321672575
} MissionResultKey;

struct MissionRaceMode {
    /* 000 */ MissionMode base;
};

struct MissionResult {
    /* 000 */ s32 missionId;
    /* 004 */ s32 character;
    /* 008 */ s32 distance;  /* racer counter 0 >> 12 */
    /* 00c */ s32 stars;  /* 0..10 */
    /* 010 */ u8 unk_10;
    /* 011 */ u8 wasQuit;  /* restart or quit from the pause menu */
    /* 012 */ u8 hasFailed;
};

#ifdef __cplusplus
extern "C" {
#endif

void MissionResult_ctor(u8 *p0);
void MissionResult_SetMissionId(u8 *p0, s32 p1);
void MissionResult_SetCharacter(u8 *p0, s32 p1);
void MissionResult_SetDistance(u8 *p0, s32 p1);
void MissionResult_SetStars(u8 *p0, s32 p1);
void MissionResult_SetWasQuit(u8 *p0, s32 p1);
void MissionResult_SetFailed(u8 *p0, s32 p1);
s32 MissionResult_GetMissionId(u8 *p0);
s32 MissionResult_GetCharacter(u8 *p0);
s32 MissionResult_GetDistance(u8 *p0);
s32 MissionResult_GetStars(u8 *p0);
s32 MissionResult_WasQuit(u8 *p0);
s32 MissionResult_HasFailed(u8 *p0);
BOOL MissionResult_IsStarringMission(void *unused, int id);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MISSION_MISSIONRESULT_H */
