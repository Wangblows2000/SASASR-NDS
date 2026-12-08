#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x50]; u8 buf[0x14]; } UnkStruct_020ae64c;

BOOL func_020ae558(UnkStruct_020ae64c *, s32, s32, BOOL *);
void func_020acd44(void *, const void *, s32);
BOOL func_020ae614(UnkStruct_020ae64c *);

BOOL func_020ae64c(UnkStruct_020ae64c *o, const void *data, s32 len) {
    BOOL dropped;
    BOOL r = FALSE;
    if (!func_020ae558(o, 0, len + 7, &dropped)) return r;
    if (dropped) return TRUE;
    func_020acd44(o->buf, data, len);
    if (func_020ae614(o)) r = TRUE;
    return r;
}

#pragma thumb reset
