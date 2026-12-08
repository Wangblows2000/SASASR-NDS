#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_021252cc;

typedef struct UnkCb_020c2074 {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, UnkMtx_021252cc *m, struct UnkCb_020c2074 *cb);
    void (*end)(void *r, struct UnkCb_020c2074 *cb, u32 p, UnkMtx_021252cc *m);
} UnkCb_020c2074;

typedef struct UnkRenderer_020c2074 {
    u8 pad0[0x74];
    UnkCb_020c2074 *cb;
} UnkRenderer_020c2074;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2074 *rnd;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_02113a38 {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} UnkStruct_02113a38;

typedef struct UnkStruct_020c2074 {
    u8 pad0[0x30];
    BOOL drawn;
} UnkStruct_020c2074;

extern UnkStruct_0212513c data_0212513c;
extern UnkMtx_021252cc data_021252cc[];
extern UnkStruct_02113a38 data_02113a38;
extern UnkMtx_021252cc data_02113a40;

static inline UnkMtx_021252cc *GetCurMtx(void) {
    if (data_0212513c.flag) {
        data_02113a38.tx = data_021252cc[data_0212513c.idx].tx;
        data_02113a38.ty = data_021252cc[data_0212513c.idx].ty;
        return &data_02113a40;
    }
    return &data_021252cc[data_0212513c.idx];
}

void func_020c2074(UnkStruct_020c2074 *o, u32 p) {
    UnkCb_020c2074 *cb = data_0212513c.rnd->cb;
    if (cb->begin != 0) {
        if (!cb->begin(p, GetCurMtx(), cb)) {
            o->drawn = FALSE;
            return;
        }
        o->drawn = TRUE;
    }
    if (cb->end != 0) {
        cb->end(data_0212513c.rnd, cb, p, GetCurMtx());
    }
}

#pragma thumb reset
