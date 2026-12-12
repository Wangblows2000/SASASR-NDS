#include <nitro/types.h>
#include "w16/res.h"

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x48];
    UnkRes_w16 *fd0;
    UnkRes_w16 *fd4;
    UnkRes_w16 *fd8;
    u8 fdc;
} UnkStruct_020578e0;

extern u16 data_0210a3b4;
u32 func_02056250(UnkRes_w16 *r);
s32 func_02056120(UnkRes_w16 *r, u32 size, u32 align);
void func_020560f8(void *p, s32 a, u32 b);
void func_02056220(void *p);
void func_02056718(void *p);
void func_0205672c(void *p);

static inline void *getA_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

#pragma thumb on
s32 func_020578e0(UnkStruct_020578e0 *o, u32 n) {
    u32 a;
    u32 b;
    u32 sa;
    u32 sb;
    void *firstA;
    void *firstB;
    u8 i;

    if (n > o->fdc) {
        return 1;
    }
    if (o->fd4->loaded == 0) {
        return 1;
    }
    a = func_02056250(o->fd8);
    b = func_02056250(o->fd0);
    if (a == 0 || b == 0) {
        return 1;
    }
    sa = a / n;
    sa &= ~3;
    sb = b / n;
    sb &= ~3;
    if (sa == 0 || sb == 0) {
        return 1;
    }
    firstA = NULL;
    firstB = NULL;
    for (i = 0; i < n; i++) {
        s32 p = func_02056120(o->fd8, sa, 4);
        void *e = getA_020578e0(o, i);
        if (e != NULL) {
            func_020560f8(e, p, sa);
            func_02056220(e);
            if (i == 0) {
                firstA = e;
            }
        }
        p = func_02056120(o->fd0, sb, data_0210a3b4);
        e = getB_020578e0(o, i);
        if (e != NULL) {
            func_020560f8(e, p, sb);
            func_02056220(e);
            if (i == 0) {
                firstB = e;
            }
        }
    }
    func_02056220(o->fd8);
    func_02056220(o->fd0);
    if (firstA != NULL) {
        func_02056718(firstA);
    }
    if (firstB != NULL) {
        func_0205672c(firstB);
    }
    return 0;
}
#pragma thumb reset
