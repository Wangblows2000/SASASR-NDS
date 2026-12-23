#ifndef LIBS_NITROSYSTEM_SND_MAIN_H
#define LIBS_NITROSYSTEM_SND_MAIN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

typedef struct SndMainState SndMainState;

typedef enum MainState {
    MAINSTATE_NONE = 0,
    MAINSTATE_BOOT = 1,
    MAINSTATE_FRONT_END = 2,
    MAINSTATE_RACE = 3
} MainState;

#ifdef __cplusplus
extern "C" {
#endif

extern SndMainState sState_main;

void NNS_SndInit(void);
void NNS_SndMain(void);
void BeginSleep_main(void);
void EndSleep_main(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_MAIN_H */
