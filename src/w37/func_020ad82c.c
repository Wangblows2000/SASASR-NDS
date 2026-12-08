#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 base; s32 pad4; u16 seq; } UnkStruct_020ad82c_e;
typedef struct {
    u8 pad0[0x50];
    u8 sub50[8];
    s32 unk58;
    u8 pad5c[4];
    s32 list;     /* 0x60 */
} UnkStruct_020ad82c;

s32 func_0209ae5c(s32);
UnkStruct_020ad82c_e *func_0209ae60(s32, s32);
s32 func_020ad7a0(u16, s32);
void func_0209af3c(s32, s32);
void func_020acd7c(void *, s32, s32);

BOOL func_020ad82c(UnkStruct_020ad82c *o, s32 seq) {
    s32 i;
    s32 n;
    s32 base;
    n = func_0209ae5c(o->list);
    if (n == 0) return TRUE;
    for (i = 0; i < n; i++) {
        if (func_020ad7a0(func_0209ae60(o->list, i)->seq, seq) >= 0) break;
    }
    if (i == 0) return TRUE;
    while (i--) {
        func_0209af3c(o->list, i);
    }
    n = func_0209ae5c(o->list);
    if (n == 0) {
        o->unk58 = 0;
        return TRUE;
    }
    base = func_0209ae60(o->list, 0)->base;
    for (i = 0; i < n; i++) {
        func_0209ae60(o->list, i)->base -= base;
    }
    func_020acd7c(o->sub50, 0, base);
    return TRUE;
}

#pragma thumb reset
