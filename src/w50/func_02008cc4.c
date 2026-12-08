#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24[4];
} Obj_02008cc4;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
} Disp_02008cc4;

extern u8 data_02118c0c[];
extern void *data_02114d7c;
extern Disp_02008cc4 *data_021151c4;
extern void *data_02118ba8;
extern void *data_027e018c;

void func_0201fecc(void *, s32);
void func_0203c2a8(Disp_02008cc4 *, s32, s32, s32);
void func_0205f060(void *);
void func_0205eb8c(void *, s32);
void func_02064ba8(void *, u32, s32);
void func_02064b84(void *, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
s32 func_02042fb8(void *);

#pragma thumb on

static inline BOOL IsMode2_02008cc4(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

void func_02008cc4(Obj_02008cc4 *o, BOOL flag)
{
    if (flag) {
        o->f10 = 0;
        o->f11 = 0;
    } else {
        o->f11 = 1;
        if ((u32)(o->f24[o->f18] - 1) <= 2) {
            func_0201fecc(data_02114d7c, 1);
            func_0203c2a8(data_021151c4, 0x7fff, 0x1f, 0x1800);
            data_021151c4->f12 = 1;
            func_0205f060(data_02118ba8);
            func_0205eb8c(data_02118ba8, 0);
        }
    }
    if (o->f0 == 2) {
        func_02064ba8(data_02118c0c, 0x32fbc2cf, 1);
        if ((u32)(o->f20 - 1) <= 1) {
            func_02064ac0(data_02118c0c, o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        } else if (o->f20 == 3) {
            func_02064ac0(data_02118c0c, o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
        }
        o->f0 = 3;
    } else {
        func_02064ac0(data_02118c0c, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->f4 = 3;
        if (o->f11 == 0) {
            func_02064b84(data_02118c0c, o->f1c, 1);
            if (IsMode2_02008cc4()) {
                func_02064ba8(data_02118c0c, 0xee287c7a, 1);
            }
            if ((u32)(o->f20 - 1) <= 1) {
                func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
            } else if (o->f20 == 3) {
                func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
            }
            o->f0 = 1;
            o->f8 = func_02042fb8(data_027e018c);
            o->fc = 0;
        }
    }
    func_02064ac0(data_02118c0c, 0x87b8f6a8, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
}

#pragma thumb reset
