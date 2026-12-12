#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
} UnkArg_02051538;

extern void *data_027e018c;
extern u8 data_02118c0c[];
extern char data_021087f8[];
extern char data_0210880c[];
void func_0206c650(void *, s32);
s32 func_0204316c(void *);
void *func_02043154(void *);
u16 *func_020417ec(void *);
const char *func_02064ca4(void *, u32, u32);
u32 func_0204f3c0(const char *, u16 *, u32);
void *func_02042ed0(void *);
u8 *func_02042ecc(void *);
s32 func_02040d80(void *);
s32 func_02040d84(void *, s32);
BOOL func_02040eb4(void *, u32);
void func_02042fcc(void *);
void func_020409f0(void *);
u32 func_020dea4c(void);
void func_020407e8(void *, u32, u32, u16 *, u16 *, u16 *, s32);

#pragma thumb on
void func_02051538(void *unused, UnkArg_02051538 *arg)
{
    u16 title[0x31];
    u16 body[0x60];
    func_0206c650(arg->f14, 1);
    if (func_0204316c(data_027e018c) != 10) {
        return;
    }
    if (func_02042ed0(data_027e018c) == 0) {
        return;
    }
    if (func_02040d80(func_02042ed0(data_027e018c)) == 0) {
        u16 *name = func_020417ec(func_02043154(data_027e018c));
        const char *s;
        s32 n = 0;
        void *w;
        const u16 *p = name;
        while (*p++ != 0)
            n++;
        s = func_02064ca4(data_02118c0c, 0xdf93125b, 0x6856a5bb);
        if (s == 0)
            s = data_021087f8;
        func_0204f3c0(s, &title[1], 0x30);
        s = func_02064ca4(data_02118c0c, 0xdf93125b, 0x400b988c);
        if (s == 0)
            s = data_0210880c;
        func_0204f3c0(s, body, 0x60);
        w = func_02042ed0(data_027e018c);
        func_020407e8(w, 0x008002d2, func_020dea4c(), &title[1], body, name, n);
    } else {
        u8 *o = func_02042ecc(data_027e018c);
        if (!func_02040eb4(func_02042ed0(data_027e018c), *(u32 *)(o + 0x31b0))) {
            func_02042fcc(data_027e018c);
            func_0206c650(arg->f14, 0);
        }
        if (func_02040d80(func_02042ed0(data_027e018c)) == 2) {
            s32 st = func_02040d84(func_02042ed0(data_027e018c), 1);
            if ((u32)(st - 3) <= 2) {
                func_020409f0(func_02042ed0(data_027e018c));
            }
        }
    }
}
#pragma thumb reset
