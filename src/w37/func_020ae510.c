#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; u16 seq; s32 time; } UnkStruct_020ae510_e;
typedef struct { u8 pad0[0x58]; s32 unk58; u8 pad5c[4]; s32 list; } UnkStruct_020ae510;

s32 func_0209c198(void);
s32 func_0209ae5c(s32);
void func_0209ae78(s32, void *);

BOOL func_020ae510(UnkStruct_020ae510 *o, u16 seq, s32 len) {
    UnkStruct_020ae510_e e = {0};
    s32 n;
    e.pos = o->unk58;
    e.len = len;
    e.seq = seq;
    e.time = func_0209c198();
    n = func_0209ae5c(o->list);
    func_0209ae78(o->list, &e);
    return func_0209ae5c(o->list) == n + 1 ? TRUE : FALSE;
}

#pragma thumb reset
