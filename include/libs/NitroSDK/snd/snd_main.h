#ifndef LIBS_NITROSDK_SND_SND_MAIN_H
#define LIBS_NITROSDK_SND_SND_MAIN_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sInitialized_snd_main[];
extern u8 sSndMutex[];

void SND_Init(void);
void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_MAIN_H */
