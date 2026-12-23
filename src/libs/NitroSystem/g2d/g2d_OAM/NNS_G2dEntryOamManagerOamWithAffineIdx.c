// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct UnkOam_020c1788 {
    union {
        u32 attr01;
        struct {
            u32 pad0 : 8;
            u32 rsMode : 2;
            u32 pad1 : 22;
        };
        struct {
            u16 attr0;
            u16 attr1;
        };
    };
    u16 attr2;
    u16 attr3;
} UnkOam_020c1788;

typedef struct UnkStruct_020c1788 {
    u32 idx;
    u16 start;
    u16 end;
    u16 cur;
} UnkStruct_020c1788;

typedef struct UnkMgr_0212417c {
    u8 pad0[0x100];
    UnkOam_020c1788 oam[128];
    u8 pad500[0x40];
} UnkMgr_0212417c;

extern "C" UnkMgr_0212417c oamCache_[];

static inline UnkOam_020c1788 *GetOamBuf(u32 idx) {
    return oamCache_[idx].oam;
}

static inline BOOL IsValid(UnkStruct_020c1788 *c) {
    return c->cur <= c->end + 1 && c->start <= c->end;
}

static inline u16 GetCapacity(UnkStruct_020c1788 *c) {
    if (IsValid(c)) {
        return c->end - c->cur + 1;
    }
    return 0;
}

static inline BOOL HasSpace(UnkStruct_020c1788 *c, u16 n) {
    if (GetCapacity(c) >= n) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" BOOL NNS_G2dEntryOamManagerOamWithAffineIdx(UnkStruct_020c1788 *c, const UnkOam_020c1788 *src, u16 affine) {
    BOOL ok = HasSpace(c, 1);
    if (ok) {
        UnkOam_020c1788 *buf = GetOamBuf(c->idx);
        UnkOam_020c1788 *dst;
        dst = &buf[*(volatile u16 *)&c->cur];
        dst->attr0 = src->attr0;
        dst->attr1 = src->attr1;
        dst->attr2 = src->attr2;
        if (affine != 0xfffe && (dst->rsMode & 1)) {
            dst->attr01 = (dst->attr01 & 0xc1ffffff) | (((u32)affine << 27) >> 2);
        }
        c->cur++;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
