// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkFrame_020c1e20 {
    u16 idx;
    u16 rot;
    union {
        struct {
            s32 sx;
            s32 sy;
        };
        struct {
            s16 px;
            s16 py;
        };
    };
    s16 tx;
    s16 ty;
} UnkFrame_020c1e20;

typedef struct UnkPair_020c1e20 {
    u32 a;
    u32 b;
} UnkPair_020c1e20;

typedef struct UnkPltt_020c1e20 {
    u32 unk0;
    UnkPair_020c1e20 *tab;
} UnkPltt_020c1e20;

typedef struct UnkBank_020c1e20 {
    u8 pad0[0xc];
    UnkPltt_020c1e20 *pltt;
} UnkBank_020c1e20;

typedef struct UnkSeq_020c1e20 {
    u32 unk0;
    u32 type;
} UnkSeq_020c1e20;

typedef struct UnkHdr_020c1e20 {
    u32 unk0;
    u16 num;
} UnkHdr_020c1e20;

typedef struct UnkStruct_020c1e20 {
    u32 unk0;
    UnkHdr_020c1e20 *hdr;
    u8 pad8[0x14];
    UnkSeq_020c1e20 *seq;
    u8 pad20[0x10];
    void *cell;
    UnkBank_020c1e20 *bank;
    s32 handle;
    u8 trans[4];
} UnkStruct_020c1e20;

extern "C" {
UnkFrame_020c1e20 *func_020c147c(UnkStruct_020c1e20 *o);
void *func_020c120c(UnkBank_020c1e20 *bank, u32 idx);
void func_020c1dfc(void *t, s32 p1);
void func_020c1de4(void *t, s32 sx, s32 sy);
void func_020c1dd0(void *t, u16 rot);
void func_020c1db8(void *t, s32 x, s32 y);
void func_020c2e38(s32 handle, u32 a, u32 b);
void func_020c1e20(UnkStruct_020c1e20 *o);
}

static inline BOOL HasPltt(UnkBank_020c1e20 *bank) {
    return bank->pltt != 0;
}

static inline BOOL IsValidHandle(UnkStruct_020c1e20 *o) {
    return o->handle != -1;
}

void func_020c1e20(UnkStruct_020c1e20 *o) {
    UnkFrame_020c1e20 *f;
    UnkBank_020c1e20 *bank;
    u8 type;
    if (o->hdr->num == 0) {
        return;
    }
    f = func_020c147c(o);
    bank = o->bank;
    o->cell = func_020c120c(bank, f->idx);
    type = o->seq->type;
    func_020c1dfc(o->trans, 1);
    if (type != 0) {
        if (type == 2) {
            func_020c1db8(o->trans, f->px, f->py);
        } else {
            func_020c1de4(o->trans, f->sx, f->sy);
            func_020c1dd0(o->trans, f->rot);
            func_020c1db8(o->trans, f->tx, f->ty);
        }
    }
    if (HasPltt(bank) && IsValidHandle(o)) {
        UnkPair_020c1e20 *e = &bank->pltt->tab[f->idx];
        func_020c2e38(*(volatile s32 *)&o->handle, e->a, e->b);
    }
}

#pragma thumb reset
