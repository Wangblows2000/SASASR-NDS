#ifndef GAME_PARAMS_FRONTENDPARAMS_H
#define GAME_PARAMS_FRONTENDPARAMS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"

typedef struct FrontEndParamFiles FrontEndParamFiles;
typedef struct FrontEndParams FrontEndParams;
typedef struct ParamFile ParamFile;
typedef struct UnkRef_0204ad64 UnkRef_0204ad64;

typedef enum FrontEndTableKey {
    PARAM_TABLE_RACERS = 2972177234,
    PARAM_TABLE_TRACKS = 1132025370,
    PARAM_TABLE_MUSIC = 1947068459,
    PARAM_TABLE_GP_CUPS = 345863414,
    PARAM_TABLE_MISSIONS = 4036183734
} FrontEndTableKey;

typedef enum FrontEndColumnKey {
    PARAM_COLUMN_NAME = 494911069,
    PARAM_COLUMN_PRICE = 1661224144,
    PARAM_COLUMN_RACE1 = 448661228,
    PARAM_COLUMN_RACE2 = 4073357353,
    PARAM_COLUMN_RACE3 = 611804586,
    PARAM_COLUMN_RACE4 = 168167174,
    PARAM_COLUMN_STAT_SPEED = 2123835899,
    PARAM_COLUMN_STAT_ACCEL = 287000388,
    PARAM_COLUMN_STAT_WEIGHT = 3282711618
} FrontEndColumnKey;

struct FrontEndParamFiles {
    /* 000 */ void *missionData;
    /* 004 */ void *data;
    /* 008 */ const char *packagePath;
};

struct FrontEndParams {
    /* 000 */ ParamFile file;  /* Racers, Tracks, Music, GPCups */
    /* 01c */ ParamFile missionFile;  /* Missions */
};

struct UnkRef_0204ad64 {
    s32 f0;
};

#ifdef __cplusplus
extern "C" {
#endif

extern FrontEndParamFiles *sFrontEndParamFiles;
extern char data_02108304[];
extern char data_02108320[];
extern char data_02108334[];
extern char data_02108374[];
extern char data_021083bc[];
extern char data_021083cc[];

void FrontEndParams_Load(UnkRef_0204ad64 *o);
void FrontEndParams_Unload(void);
s32 FrontEndParams_GetFile(s32 p0);
s32 FrontEndParams_GetMissionFile(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PARAMS_FRONTENDPARAMS_H */
