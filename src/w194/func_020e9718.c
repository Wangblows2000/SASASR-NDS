#include <nitro/types.h>

typedef struct {
    u32 start;
    u32 size;
    u32 data;
} UnkStruct_020e96e0;

typedef struct {
    u32 start;
    u32 info;
    u32 action;
    UnkStruct_020e96e0 *tabStart;
    UnkStruct_020e96e0 *tabEnd;
} UnkStruct_020e9718;

BOOL __FindExceptionTable(UnkStruct_020e9718 *ctx, u32 pc);
UnkStruct_020e96e0 *func_020e96e0(UnkStruct_020e96e0 *tab, int count, u32 addr);
const u8 *func_020ea69c(u32 p);
const u8 *func_020e9684(const u8 *p, u32 *out);

#pragma thumb on
void func_020e9718(u32 pc, UnkStruct_020e9718 *ctx) {
    u32 len;
    u32 size;
    u32 action;
    UnkStruct_020e96e0 *e;
    const u8 *p;
    u32 off;
    u32 pos;

    ctx->info = 0;
    ctx->action = 0;
    if (!__FindExceptionTable(ctx, pc)) {
        return;
    }
    e = func_020e96e0(ctx->tabStart, (int)((u32)ctx->tabEnd - (u32)ctx->tabStart) / 12, pc);
    if (e == NULL) {
        return;
    }
    ctx->info = (e->size & 1) ? (u32)&e->data : e->data;
    ctx->start = e->start;
    off = pc - e->start;
    p = func_020ea69c(*(volatile u32 *)&ctx->info);
    pos = 0;
    for (;;) {
        p = func_020e9684(p, &len);
        if (len == 0) {
            return;
        }
        p = func_020e9684(p, &size);
        p = func_020e9684(p, &action);
        pos += len;
        if (off < pos) {
            return;
        }
        pos += size;
        if (off <= pos) {
            ctx->action = ctx->info + action;
            return;
        }
    }
}
#pragma thumb reset
