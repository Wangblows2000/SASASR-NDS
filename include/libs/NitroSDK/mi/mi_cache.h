#ifndef LIBS_NITROSDK_MI_MI_CACHE_H
#define LIBS_NITROSDK_MI_MI_CACHE_H

#include <nitro/types.h>
#include "base.h"

typedef struct MICache MICache;
typedef struct MICachePage MICachePage;
typedef struct UnkCb_020d61b4 UnkCb_020d61b4;
typedef struct UnkStruct_020d5f74 UnkStruct_020d5f74;

struct MICache {
    /* 000 */ u32 pageWidth;  /* log2 of the page size */
    /* 004 */ MICachePage *valid;  /* most recent first */
    /* 008 */ MICachePage *invalid;  /* free */
    /* 00c */ MICachePage *loading;  /* requested, not read yet */
    /* 010 */ s32 validTotal;
    /* 014 */ s32 invalidTotal;
    /* 018 */ s32 loadingTotal;  /* goes down for each requested page and up when it is read */
};

struct MICachePage {
    /* 000 */ struct MICachePage *next;
    /* 004 */ u32 pageNo;
    /* 008 */ u8 *buffer;
};

struct UnkStruct_020d5f74 {
    u32 shift;
    u32 f4;
    MICachePage *free;
    u32 fc;
    u32 f10;
    u32 count;
    u32 f18;
};

struct UnkCb_020d61b4 {
    void *ctx;
    void (*fn)(void *ctx, u8 *data, u32 offset, u32 size);
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sWarned_mi_cache;

void MI_InitCache(UnkStruct_020d5f74 *p, u32 size, u8 *buf, u32 bufSize);
void MIi_TouchCachePages(MICache *o, u32 base, u32 mask);
BOOL MI_ReadCache(MICache *m, u8 *dst, u32 offs, u32 size);
void MI_LoadCache(MICache *p, UnkCb_020d61b4 *cb);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_CACHE_H */
