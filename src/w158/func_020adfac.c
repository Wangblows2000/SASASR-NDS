#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[8]; u16 seq; } UnkStruct_020adfac_e;
typedef struct { u8 pad0[0x60]; s32 list; } UnkStruct_020adfac;

s32 func_020ad77c(const u8 *, s32);
BOOL func_020ad804(UnkStruct_020adfac *);
s32 func_0209ae5c(s32);
UnkStruct_020adfac_e *func_0209ae60(s32, s32);
s32 func_020ad7a0(u16, s32);
BOOL func_020aeb58(UnkStruct_020adfac *, UnkStruct_020adfac_e *);

BOOL func_020adfac(UnkStruct_020adfac *o, const u8 *data, s32 len) {
    volatile s32 lo;
    s32 hi;
    s32 n;
    s32 i;
    UnkStruct_020adfac_e *e;
    BOOL ret = FALSE;
    lo = func_020ad77c(data, 0);
    if (len == 2) {
        hi = lo;
    } else if (len == 4) {
        hi = func_020ad77c(data, 2);
    } else {
        if (func_020ad804(o)) ret = TRUE;
        return ret;
    }
    n = func_0209ae5c(o->list);
    for (i = 0; i < n; i++) {
        e = func_0209ae60(o->list, i);
        if (func_020ad7a0(e->seq, lo) >= 0 && func_020ad7a0(e->seq, hi) <= 0) {
            if (!func_020aeb58(o, e)) return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
