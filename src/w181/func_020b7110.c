#include <nitro/types.h>
#include <w40/soc.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xac];
    volatile s16 flags;
    s8 block;
    s8 type;
} UnkStruct_020b7110;

typedef struct {
    int f0;
    int f4;
} UnkStruct_020b7110_cnt;

extern UnkStruct_020b7110_cnt data_02121c3c;

UnkStruct_020b7110 *func_020b71e8(void *cfg);
void *func_020b6fb4(void (*cb)(void), void *s, int flags);
void func_020b70a0(UnkStruct_020b7110 *s, void *m);
void func_020b718c(void);

static inline BOOL IsOpen(UnkStruct_020b7110 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        if ((s->flags & 1) != 0) {
            r = TRUE;
        } else {
            r = FALSE;
        }
    }
    return r;
}

static inline BOOL IsStream(UnkStruct_020b7110 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int func_020b7110(void *cfg) {
    UnkStruct_020b7110 *s;
    if (data_021136cc == NULL) {
        return -39;
    }
    s = func_020b71e8(cfg);
    if (s == NULL) {
        return -49;
    }
    func_020b70a0(s, func_020b6fb4(func_020b718c, s, 1));
    if (IsOpen(s) != FALSE) {
        if (IsStream(s) != FALSE) {
            data_02121c3c.f0++;
        } else {
            data_02121c3c.f4++;
        }
    }
    return (int)s;
}

#pragma thumb reset
