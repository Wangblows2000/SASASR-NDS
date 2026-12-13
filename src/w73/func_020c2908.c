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

typedef struct UnkRenderer_020c2908 {
    u8 pad0[0x7c];
    u32 flags;
} UnkRenderer_020c2908;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    UnkRenderer_020c2908 *rnd;
    s32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_021251cc {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkStruct_021251cc;

extern UnkStruct_0212513c data_0212513c;
extern UnkMtx_021252cc data_021252cc[];
extern UnkMtx_021252cc data_021255cc[];
extern u32 data_0212514c[];
extern UnkStruct_021251cc data_021251cc[];

static inline void PushMtx(void) {
    BOOL ok = TRUE;
    s32 next = data_0212513c.idx + 1;
    if (next >= 32) {
        ok = FALSE;
    }
    if (ok) {
        if (data_0212513c.flag) {
            s32 cur = *(volatile s32 *)&data_0212513c.idx;
            data_021252cc[next].tx = data_021252cc[cur].tx;
            data_021252cc[next].ty = data_021252cc[cur].ty;
            data_0212514c[next] = data_0212514c[cur];
        } else {
            s32 cur = *(volatile s32 *)&data_0212513c.idx;
            data_021252cc[next] = data_021252cc[cur];
            data_021255cc[next] = data_021255cc[cur];
            data_0212514c[next] = data_0212514c[cur];
        }
        data_0212513c.idx = next;
    }
}

void func_020c2908(void) {
    if (!(data_0212513c.rnd->flags & 1)) {
        u16 prev = data_0212513c.idx;
        PushMtx();
        data_021251cc[(u16)data_0212513c.idx] = data_021251cc[prev];
        if (data_021251cc[prev].state == 1) {
            data_021251cc[(u16)data_0212513c.idx].state = 2;
        } else {
            data_021251cc[(u16)data_0212513c.idx].state = data_021251cc[prev].state;
        }
    } else {
        PushMtx();
    }
}

#pragma thumb reset
