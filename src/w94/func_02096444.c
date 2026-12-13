#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[12];
} UnkEnt_02096444;

typedef struct {
    u32 unk0;
    s32 unk4;
    u8 pad8[0x20c];
} UnkInfo_02096444;

u8 *func_020996c0(void);
u32 func_020909ac(void);
s32 func_0207534c(u32, UnkEnt_02096444 *);
BOOL func_020751dc(UnkEnt_02096444 *);
BOOL func_020999c4(s32);
u32 func_020a3588(u32, s32, u32 *);
u32 func_020a3480(u32, u32, UnkInfo_02096444 *);
BOOL func_02099e14(UnkInfo_02096444 *);
void func_02099ac8(void);
s32 func_02096278(s32, s32);
u64 func_020d7dd8(void);

#define F64(o) (*(u64 *)(func_020996c0() + (o)))
#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define S32(o) (*(s32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02096444(s32 a0, s32 a1, s32 a2) {
    UnkInfo_02096444 info;
    u32 idx;
    BOOL found = FALSE;
    s32 h;
    s32 i;
    u32 err;
    u64 t;

    if (a1 == 0) {
        F8(0x621)++;
        F8(0x621) = F8(0x621) % S32(0x6d4);
    }
    F8(0x14) = 3;
    for (i = 0; i < S32(0x6d4);) {
        h = func_0207534c(func_020909ac(),
                          &((UnkEnt_02096444 *)F32(0x68c))[(func_020996c0() + 0x694)[F8(0x621)]]);
        if (h != 0 && h != -1) {
            if (func_020751dc(&((UnkEnt_02096444 *)F32(0x68c))[(func_020996c0() + 0x694)[F8(0x621)]]) &&
                !func_020999c4(h)) {
                err = func_020a3588(*(u32 *)func_020996c0(), h, &idx);
                err |= func_020a3480(*(u32 *)func_020996c0(), idx, &info);
                if (!func_02099e14(&info) && err == 0 && info.unk4 == 4) {
                    found = TRUE;
                    break;
                }
            }
        }
        i++;
        F8(0x621) = (i + F8(0x621)) % S32(0x6d4);
    }
    if (found) {
        if (h == a2) {
            a0 = 1;
        }
        func_02099ac8();
        F8(0x56a) = 0xff;
        F32(0x554) = h;
        return func_02096278(h, a0);
    }
    F32(0x644) = 3000;
    t = func_020d7dd8();
    F64(0x648) = t;
    F32(0x638) = 0;
    return 0;
}

#pragma thumb reset
