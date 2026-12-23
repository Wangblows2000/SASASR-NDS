#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 table; s32 list; } UnkStruct_020aef28_ctx;
typedef struct UnkStruct_020aef28 {
    u8 pad0[8];
    UnkStruct_020aef28_ctx *ctx;
    s32 state;    /* 0x0c */
    u8 pad10[4];
    s32 unk14;
    u8 pad18[0x24 - 0x18];
    s32 depth;    /* 0x24 */
} UnkStruct_020aef28;

s32 ArrayLength(s32);
UnkStruct_020aef28 **ArrayNth(s32, s32);
void ArrayDeleteAt(s32, s32);
void TableRemove(s32, void *);

void gti2FreeSocketConnection(UnkStruct_020aef28 *o) {
    s32 i;
    s32 n;
    if (o->unk14 != 0) return;
    if (o->depth != 0) return;
    if (o->state == 7) {
        n = ArrayLength(o->ctx->list);
        for (i = 0; i < n; i++) {
            if (o == *ArrayNth(o->ctx->list, i)) {
                ArrayDeleteAt(o->ctx->list, i);
                return;
            }
        }
    } else {
        TableRemove(o->ctx->table, &o);
    }
}

#pragma thumb reset
