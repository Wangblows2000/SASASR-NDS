#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_020972d4;

u8 *func_020996c0(void);
s32 func_02099778(void);
UnkEnt_020972d4 *func_020999a4(s32);
UnkEnt_020972d4 *func_020999c4(u32);
BOOL func_02099adc(void);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096258(void);
void func_02091c64(s32);
void func_02099ac8(void);
s32 func_02097cd4(u32, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_020972d4(u32 mask) {
    u32 kick[32];
    u32 keep[32];
    BOOL self;
    BOOL ret;
    int nm;
    int nk;
    s32 i;
    s32 j;
    s32 k;
    self = FALSE;
    nk = 0;
    nm = 0;
    ret = TRUE;
    for (i = 1; i < func_02099778(); i++) {
        UnkEnt_020972d4 *e = func_020999a4(i);
        if (e != NULL) {
            if ((1 << e->unk16) & mask) {
                keep[nm] = e->unk0; nm++;
            } else {
                kick[nk] = e->unk0; nk++;
            }
        }
    }
    if (func_02099adc()) {
        UnkEnt_020972d4 *me = (UnkEnt_020972d4 *)(func_020996c0() + 0x554);
        if (mask & (1 << me->unk16)) {
            keep[nm] = me->unk0; nm++;
        } else {
            kick[nk] = me->unk0; nk++;
            self = TRUE;
        }
    }
    for (j = 0; j < nm; j++) {
        u32 id = keep[j];
        UnkEnt_020972d4 *e = func_020999c4(id);
        if (func_02099adc() && e == NULL && id == F32(0x554)) {
            e = (UnkEnt_020972d4 *)(func_020996c0() + 0x554);
        }
        if (e != NULL) {
            func_02094eb8(0x10, id, e->unk4, e->unkC, kick, nk);
            if (func_02096258()) {
                ret = FALSE;
            }
        }
    }
    F8(0x629) = 1;
    if (self) {
        func_02091c64(F8(0x56a));
        func_02099ac8();
    }
    for (nm = 0; nm < nk; nm++) {
        s32 r = func_02097cd4(kick[nm], 0);
        if (r != 0xff) {
            func_02091c64(r);
        }
    }
    F8(0x629) = 0;
    return ret;
}

#pragma thumb reset
