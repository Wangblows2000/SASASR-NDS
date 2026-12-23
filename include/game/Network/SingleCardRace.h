#ifndef GAME_NETWORK_SINGLECARDRACE_H
#define GAME_NETWORK_SINGLECARDRACE_H

#include <nitro/types.h>
#include "base.h"

typedef struct SingleCardSetup SingleCardSetup;

struct SingleCardSetup {
    /* 000 */ u16 environment : 4;  /* bits 0-3; SingleCardRace_Start (020186a8) takes the four in this order and writes them */
    /* 000 */ u16 trackDifficulty : 4;  /* bits 4-7; to RaceSetup environment, trackDifficulty, character[0] and character[1] */
    /* 000 */ u16 hostCharacter : 4;  /* bits 8-11 */
    /* 000 */ u16 guestCharacter : 4;  /* bits 12-15 */
};

#ifdef __cplusplus
extern "C" {
#endif

void SingleCardRace_Start(s32 a, s32 b, s32 c, s32 d);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_SINGLECARDRACE_H */
