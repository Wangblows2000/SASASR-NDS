/* w57: bump allocator over a UnkRes_w16 region (func_02056120 and inlined copies). */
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
void func_02028d7c(const char *fmt, ...);

static inline BOOL ResIsCur_w57(UnkRes_w16 *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (data_02118b2c.f14 == r) {
        return TRUE;
    }
    if (data_02118b2c.f4 == r) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 ResAlloc_w57(UnkRes_w16 *r, u32 size, u32 align) {
    u32 rem;
    u32 end;
    if (r->loaded == 1) {
        func_02028d7c(data_02109104, r->name);
        return 0;
    }
    rem = (u32)r->fc % align;
    if (rem != 0) {
        r->fc += align - rem;
    }
    end = r->fc + size;
    if (end >= (u32)(r->f4 + r->f8)) {
        func_02028d7c(data_02109144, size, r->name);
        func_02028d7c(data_0210916c, r->name, r->hash);
        func_02028d7c(data_02109184, r->f8, r->fc - r->f4, r->f8 - (r->fc - r->f4), r->f4, r->f4 + r->f8);
        if (r->loaded) {
            func_02028d7c(data_021091c8);
        }
        if (ResIsCur_w57(r)) {
            func_02028d7c(data_021091d8);
        }
        func_02028d7c(data_021091e8);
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
