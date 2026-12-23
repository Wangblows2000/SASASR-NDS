#ifndef LIBS_NITROSDK_SND_SND_UTIL_H
#define LIBS_NITROSDK_SND_SND_UTIL_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern const u8 sVolumeTable_snd_util[];

u16 SND_CalcChannelVolume(s32 db);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_UTIL_H */
