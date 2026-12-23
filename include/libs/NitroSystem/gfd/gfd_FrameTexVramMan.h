#ifndef LIBS_NITROSYSTEM_GFD_GFD_FRAMETEXVRAMMAN_H
#define LIBS_NITROSYSTEM_GFD_GFD_FRAMETEXVRAMMAN_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSiGfdVramRegion NNSiGfdVramRegion;
typedef struct UnkStruct_020c08e8 UnkStruct_020c08e8;

struct NNSiGfdVramRegion {
    /* 000 */ u32 head;  /* free range, relative to baseOffset; initially ffffffff */
    /* 004 */ u32 tail;
    /* 008 */ BOOL isActive;  /* 0 = region not managed */
    /* 00c */ BOOL isHalfSlot;  /* 1 for the regions at 20000 and 30000: size 10000, else 20000 */
    /* 010 */ u16 index;  /* 0..4 */
    /* 012 */ u16 unk_12;  /* ffff */
    /* 014 */ u32 baseOffset;  /* 0, 20000, 30000, 40000, 60000 in texture image space */
};

struct UnkStruct_020c08e8 {
    u32 total;
    u32 attr;
};

typedef void (*UnkCb_020c0920)(s32 i, u32 start, u32 end, u32 size, u32 f8, void *arg);

#ifdef __cplusplus
extern "C" {
#endif

extern NNSiGfdVramRegion vramRegions_[5];

void DefaultDumpCallBack_gfd_FrameTexVramMan(s32 i, u32 start, u32 end, u32 attr, u32 used, UnkStruct_020c08e8 *acc);
void NNS_GfdDumpFrmTexVramManager(void);
void NNS_GfdDumpFrmTexVramManagerEx(UnkCb_020c0920 cb, void *arg);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_GFD_GFD_FRAMETEXVRAMMAN_H */
