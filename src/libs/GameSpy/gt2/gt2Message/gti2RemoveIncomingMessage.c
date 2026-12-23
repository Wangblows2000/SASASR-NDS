#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; } UnkStruct_020adda0_e;
typedef struct { u8 pad0[0x44]; u8 sub44[0x5c - 0x44]; s32 list; } UnkStruct_020adda0;

void ArrayDeleteAt(s32, s32);
s32 ArrayLength(s32);
UnkStruct_020adda0_e *ArrayNth(s32, s32);
void gti2BufferShorten(void *, s32, s32);

void gti2RemoveIncomingMessage(UnkStruct_020adda0 *o, UnkStruct_020adda0_e *e, s32 idx) {
    s32 i;
    s32 pos = e->pos;
    s32 len = e->len;
    s32 maxEnd = 0;
    s32 n;
    ArrayDeleteAt(o->list, idx);
    n = ArrayLength(o->list);
    for (i = 0; i < n; i++) {
        UnkStruct_020adda0_e *x = ArrayNth(o->list, i);
        if (x->pos > pos) {
            s32 end;
            x->pos -= len;
            end = x->pos + x->len;
            if (maxEnd <= end) maxEnd = end;
        }
    }
    gti2BufferShorten(o->sub44, pos, len);
}

#pragma thumb reset
