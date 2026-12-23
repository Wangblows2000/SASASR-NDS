// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0212513c-0x0212514c
#include <nitro/types.h>

#pragma thumb on

struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
};

struct UnkEnt_021251cc {
    u16 unk0;
    u16 order;
    u16 state;
    u16 unk6;
};

extern "C" {
/*
 * Separate variables that share one .bss base register, not one struct: the alias analysis treats
 * them one by one, which decides the store order around both func_020c2cf0 calls. CodeWarrior sorts
 * them by size. Files that only read them declare data_0212513c as a 16-byte struct.
 */
u16 data_0212513c;          /* stack top */
u16 data_0212513e;          /* next affine order */
u32 data_02125140;          /* translation only */
void *data_02125144;        /* current renderer */
u32 data_02125148;          /* current matrix index */

extern u16 data_02113a38;
extern UnkEnt_021251cc data_021251cc[];
extern UnkMtx_021252cc data_021252cc[];
extern UnkMtx_021252cc data_021255cc[];

void func_020c2cf0(const UnkMtx_021252cc *a, const UnkMtx_021252cc *b, UnkMtx_021252cc *out);
s32 func_020cd8f4(s32 x);
void func_020c2b58(s32 sx, s32 sy, s32 sz);
}

static inline void SetScale(UnkMtx_021252cc *m, s32 sx, s32 sy) {
    m->a = sx;
    m->b = 0;
    m->c = 0;
    m->d = sy;
    m->tx = 0;
    m->ty = 0;
}

static inline void SetInvScale(UnkMtx_021252cc *m, s32 sx, s32 sy) {
    m->a = func_020cd8f4(sx);
    m->b = 0;
    m->c = 0;
    m->d = func_020cd8f4(sy);
    m->tx = 0;
    m->ty = 0;
}

static inline BOOL IsMarked(void) {
    return (BOOL)((!data_02125140 && data_02113a38 != 0xfffe) ? TRUE : FALSE);
}

static inline void MarkAffine(void) {
    if (!IsMarked()) {
        data_02113a38 = data_02125148;
    }
}

static inline void RequestAffine(void) {
    UnkEnt_021251cc *e = &data_021251cc[(u16)data_02125148];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->order = data_0212513e++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

void func_020c2b58(s32 sx, s32 sy, s32 sz) {
    UnkMtx_021252cc m;

    SetScale(&m, sx, sy);
    func_020c2cf0(&m, &data_021252cc[data_02125148], &data_021252cc[data_02125148]);
    SetInvScale(&m, sx, sy);
    func_020c2cf0(&m, &data_021255cc[data_02125148], &data_021255cc[data_02125148]);
    MarkAffine();
    RequestAffine();
}

#pragma thumb reset
