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
UnkFrame_020c1e20 *NNS_G2dGetAnimCtrlCurrentElement(UnkStruct_020c1e20 *o);
void *NNS_G2dGetCellDataByIdx(UnkBank_020c1e20 *bank, u32 idx);
void NNSi_G2dSrtcInitControl(void *t, s32 p1);
void NNSi_G2dSrtcSetSRTScale(void *t, s32 sx, s32 sy);
void NNSi_G2dSrtcSetSRTRotZ(void *t, u16 rot);
void NNSi_G2dSrtcSetTrans(void *t, s32 x, s32 y);
void NNS_G2dSetCellTransferStateRequested(s32 handle, u32 a, u32 b);
void ApplyCurrentAnimResult_(UnkStruct_020c1e20 *o);
}

static inline BOOL HasPltt(UnkBank_020c1e20 *bank) {
    return bank->pltt != 0;
}

static inline BOOL IsValidHandle(UnkStruct_020c1e20 *o) {
    return o->handle != -1;
}

void ApplyCurrentAnimResult_(UnkStruct_020c1e20 *o) {
    UnkFrame_020c1e20 *f;
    UnkBank_020c1e20 *bank;
    u8 type;
    if (o->hdr->num == 0) {
        return;
    }
    f = NNS_G2dGetAnimCtrlCurrentElement(o);
    bank = o->bank;
    o->cell = NNS_G2dGetCellDataByIdx(bank, f->idx);
    type = o->seq->type;
    NNSi_G2dSrtcInitControl(o->trans, 1);
    if (type != 0) {
        if (type == 2) {
            NNSi_G2dSrtcSetTrans(o->trans, f->px, f->py);
        } else {
            NNSi_G2dSrtcSetSRTScale(o->trans, f->sx, f->sy);
            NNSi_G2dSrtcSetSRTRotZ(o->trans, f->rot);
            NNSi_G2dSrtcSetTrans(o->trans, f->tx, f->ty);
        }
    }
    if (HasPltt(bank) && IsValidHandle(o)) {
        UnkPair_020c1e20 *e = &bank->pltt->tab[f->idx];
        NNS_G2dSetCellTransferStateRequested(*(volatile s32 *)&o->handle, e->a, e->b);
    }
}

#pragma thumb reset
