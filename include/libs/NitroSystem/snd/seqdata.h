#ifndef LIBS_NITROSYSTEM_SND_SEQDATA_H
#define LIBS_NITROSYSTEM_SND_SEQDATA_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkEnt_020c93b8 UnkEnt_020c93b8;
typedef struct UnkStruct_020c93b8 UnkStruct_020c93b8;

struct UnkEnt_020c93b8 {
    s32 id;
    u32 a;
    u32 b;
};

struct UnkStruct_020c93b8 {
    u8 pad0[0x1c];
    u32 count;
    UnkEnt_020c93b8 tab[1];
};

#ifdef __cplusplus
extern "C" {
#endif

UnkEnt_020c93b8 *NNSi_SndSeqArcGetSeqInfo(UnkStruct_020c93b8 *o, s32 i);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_SEQDATA_H */
