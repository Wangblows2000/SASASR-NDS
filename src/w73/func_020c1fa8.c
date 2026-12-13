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

typedef struct UnkStruct_0212513c {
    u16 count;
    u16 pad2;
    u32 flag;
    u32 unk8;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_02113a38 {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} UnkStruct_02113a38;

typedef struct UnkStruct_021251cc {
    u16 slot;
    u16 key;
    u16 state;
    u16 pad6;
} UnkStruct_021251cc;

typedef struct UnkStruct_021258cc {
    s32 m[4];
    s32 unk10[4];
} UnkStruct_021258cc;

extern UnkStruct_0212513c data_0212513c;
extern UnkStruct_021251cc data_021251cc[];
extern UnkStruct_021258cc data_021258cc[];
extern UnkMtx_021252cc data_021252cc[];
extern UnkMtx_021252cc data_021255cc[];
extern UnkStruct_02113a38 data_02113a38;
extern UnkMtx_021252cc data_02113a40;
void func_020d50b8(u32 val, void *dst, u32 size);

static inline UnkMtx_021252cc *GetCurMtx(void) {
    if (data_0212513c.flag) {
        data_02113a38.tx = data_021252cc[data_0212513c.idx].tx;
        data_02113a38.ty = data_021252cc[data_0212513c.idx].ty;
        return &data_02113a40;
    }
    return &data_021255cc[data_0212513c.idx];
}

static inline BOOL IsPending(UnkStruct_021251cc *e) {
    return e->state == 1 || e->state == 2;
}

void func_020c1fa8(void) {
    UnkStruct_021251cc *e = &data_021251cc[(u16)data_0212513c.idx];
    if (IsPending(e)) {
        u16 n = data_0212513c.count;
        u16 key;
        UnkMtx_021252cc *m;
        UnkStruct_021258cc *d;
        s32 i;
        if (n < 0x1f) {
            data_0212513c.count = n + 1;
        }
        key = e->key;
        e->slot = n;
        func_020d50b8(0xffffffff, data_021258cc[n].unk10, 0x10);
        m = GetCurMtx();
        d = &data_021258cc[data_021251cc[(u16)data_0212513c.idx].slot];
        d->m[0] = m->a;
        d->m[1] = m->b;
        d->m[2] = m->c;
        d->m[3] = m->d;
        for (i = (u16)data_0212513c.idx; i >= 0; i--) {
            if (key != data_021251cc[i].key) break;
            data_021251cc[i].state = 3;
            data_021251cc[i].slot = n;
        }
    }
}

#pragma thumb reset
