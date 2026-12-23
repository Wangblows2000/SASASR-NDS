/* w57: bump allocator over a UnkRes_w16 region (iSAudioHeap_Alloc and inlined copies). */
#ifndef W57_RESALLOC_H
#define W57_RESALLOC_H
#include <nitro/types.h>
#include "w16/res.h"
#ifdef __cplusplus
extern "C" {
#endif

extern char data_02109104[];
extern char data_02109144[];
extern char data_0210916c[];
extern char data_02109184[];
extern char data_021091c8[];
extern char data_021091d8[];
extern char data_021091e8[];
void Debug_Printf(const char *fmt, ...);

static inline BOOL ResIsCur_w57(UnkRes_w16 *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (gAudioHeapMan.f14 == r) {
        return TRUE;
    }
    if (gAudioHeapMan.f4 == r) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 ResAlloc_w57(UnkRes_w16 *r, u32 size, u32 align) {
    u32 rem;
    u32 end;
    if (r->loaded == 1) {
        Debug_Printf(data_02109104, r->name);
        return 0;
    }
    rem = (u32)r->fc % align;
    if (rem != 0) {
        r->fc += align - rem;
    }
    end = r->fc + size;
    if (end >= (u32)(r->f4 + r->f8)) {
        Debug_Printf(data_02109144, size, r->name);
        Debug_Printf(data_0210916c, r->name, r->hash);
        Debug_Printf(data_02109184, r->f8, r->fc - r->f4, r->f8 - (r->fc - r->f4), r->f4, r->f4 + r->f8);
        if (r->loaded) {
            Debug_Printf(data_021091c8);
        }
        if (ResIsCur_w57(r)) {
            Debug_Printf(data_021091d8);
        }
        Debug_Printf(data_021091e8);
        return 0;
    }
    {
        s32 old = r->fc;
        r->fc = end;
        return old;
    }
}

#ifdef __cplusplus
}
#endif
#endif
