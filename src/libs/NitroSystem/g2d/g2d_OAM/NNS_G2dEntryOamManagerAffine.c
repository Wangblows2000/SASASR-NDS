// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct UnkAff_020c181c {
    u16 pad0[3];
    s16 pa;
    u16 pad8[3];
    s16 pb;
    u16 pad10[3];
    s16 pc;
    u16 pad18[3];
    s16 pd;
} UnkAff_020c181c;

typedef struct UnkMgr_0212417c {
    u8 pad0[0x100];
    UnkAff_020c181c aff[32];
    u8 pad500[0x40];
} UnkMgr_0212417c;

typedef struct UnkMtx_020c181c {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} UnkMtx_020c181c;

typedef struct UnkStruct_020c181c {
    u32 idx;
    u8 pad4[6];
    u16 start;
    u16 end;
    u16 cur;
} UnkStruct_020c181c;

extern "C" UnkMgr_0212417c oamCache_[];

static inline UnkAff_020c181c *GetAffBuf(u32 idx) {
    return oamCache_[idx].aff;
}

static inline BOOL IsValid(const UnkStruct_020c181c *c) {
    return c->cur <= c->end + 1 && c->start <= c->end;
}

static inline u16 GetCapacity(const UnkStruct_020c181c *c) {
    if (IsValid(c)) {
        return c->end - c->cur + 1;
    }
    return 0;
}

static inline BOOL HasSpace(const UnkStruct_020c181c *c, u16 n) {
    if (GetCapacity(c) >= n) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" u16 NNS_G2dEntryOamManagerAffine(UnkStruct_020c181c *c, const UnkMtx_020c181c *m) {
    if (HasSpace(c, 1)) {
        u16 i = c->cur;
        UnkAff_020c181c *dst = &GetAffBuf(c->idx)[i];
        dst->pa = m->a >> 4;
        dst->pb = m->b >> 4;
        dst->pc = m->c >> 4;
        dst->pd = m->d >> 4;
        c->cur = i + 1;
        return i;
    }
    return 0xfffe;
}

#pragma thumb reset
