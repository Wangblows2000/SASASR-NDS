#ifndef LIBS_NITROSYSTEM_SND_RESOURCE_MGR_H
#define LIBS_NITROSYSTEM_SND_RESOURCE_MGR_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

typedef struct NameHash NameHash;
typedef struct ResourceKey ResourceKey;
typedef struct SndResourceLocks SndResourceLocks;

struct ResourceKey {
    /* 000 */ NameHash package;
    /* 004 */ NameHash name;
};

#ifdef __cplusplus
extern "C" {
#endif

extern SndResourceLocks sLocks_resource_mgr;

BOOL NNS_SndLockChannel(u32 mask);
void NNS_SndUnlockChannel(u32 m);
void NNS_SndUnlockCapture(u32 m);
int NNS_SndAllocAlarm(void);
void NNS_SndFreeAlarm(s32 n);
void NNSi_SndInitResourceMgr(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_RESOURCE_MGR_H */
