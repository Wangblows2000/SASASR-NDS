#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; } UnkStruct_020adda0_e;
typedef struct { u8 pad0[0x44]; u8 sub44[0x5c - 0x44]; s32 list; } UnkStruct_020adda0;

void func_0209af3c(s32, s32);
s32 func_0209ae5c(s32);
UnkStruct_020adda0_e *func_0209ae60(s32, s32);
void func_020acd7c(void *, s32, s32);

void func_020adda0(UnkStruct_020adda0 *o, UnkStruct_020adda0_e *e, s32 idx) {
    s32 i;
    s32 pos = e->pos;
    s32 len = e->len;
    s32 maxEnd = 0;
    s32 n;
    func_0209af3c(o->list, idx);
    n = func_0209ae5c(o->list);
    for (i = 0; i < n; i++) {
        UnkStruct_020adda0_e *x = func_0209ae60(o->list, i);
        if (x->pos > pos) {
            s32 end;
            x->pos -= len;
            end = x->pos + x->len;
            if (maxEnd <= end) maxEnd = end;
        }
    }
    func_020acd7c(o->sub44, pos, len);
}

#pragma thumb reset
