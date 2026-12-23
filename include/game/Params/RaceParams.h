#ifndef GAME_PARAMS_RACEPARAMS_H
#define GAME_PARAMS_RACEPARAMS_H

#include <nitro/types.h>
#include "base.h"

typedef struct RaceParams RaceParams;
typedef struct Ref_0203228c Ref_0203228c;
typedef struct UnkStruct_0203228c UnkStruct_0203228c;

struct RaceParams {
    /* 000 */ s32 unk_0;
    /* 004 */ u8 unk_4;
};

struct Ref_0203228c {
    void *ptr;
};

struct UnkStruct_0203228c {
    s32 f0;
    u8 f4;
    u8 pad5[3];
    Ref_0203228c f8;
    u8 padc[0x24 - 0xc];
    Ref_0203228c f24;
};

#ifdef __cplusplus
extern "C" {
#endif

extern void *sRacerParamsData;
extern void *sPickupParamsData;
extern char data_02106e04[];
extern char data_02106e10[];
extern char data_02106e4c[];
extern char data_02106e88[];
extern char data_02106e98[];

void RaceParams_Load(UnkStruct_0203228c *p);
s32 RaceParams_GetRacerRoot(s32 p0);
s32 RaceParams_GetPickupRoot(s32 p0);
void RaceParams_Unload(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PARAMS_RACEPARAMS_H */
