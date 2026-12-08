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

s32 func_0209ae5c(s32);
UnkStruct_020aef28 **func_0209ae60(s32, s32);
void func_0209af3c(s32, s32);
void func_0209b1f4(s32, void *);

void func_020aef28(UnkStruct_020aef28 *o) {
    s32 i;
    s32 n;
    if (o->unk14 != 0) return;
    if (o->depth != 0) return;
    if (o->state == 7) {
        n = func_0209ae5c(o->ctx->list);
        for (i = 0; i < n; i++) {
            if (o == *func_0209ae60(o->ctx->list, i)) {
                func_0209af3c(o->ctx->list, i);
                return;
            }
        }
    } else {
        func_0209b1f4(o->ctx->table, &o);
    }
}

#pragma thumb reset
