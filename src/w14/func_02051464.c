#include <nitro/types.h>

extern void *data_027e018c;
extern u8 data_02118c0c[];
extern char data_021087f8[];
extern char data_0210880c[];
void *func_02043154(void *);
u16 *func_020417ec(void *);
const char *func_02064ca4(void *, u32, u32);
u32 func_0204f3c0(const char *, u16 *, u32);
void func_02041810(void *);
void func_02042e28(void *);
void *func_02042ed0(void *);
u32 func_020dea4c(void);
void func_020407e8(void *, u32, u32, u16 *, u16 *, u16 *, s32);
void *func_02042ecc(void *);
void func_02047224(void *, s32);

#pragma thumb on
void func_02051464(void)
{
    u16 title[0x31];
    u16 body[0x60];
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
    func_02041810(func_02043154(data_027e018c));
    func_02042e28(data_027e018c);
    w = func_02042ed0(data_027e018c);
    func_020407e8(w, 0x008002d2, func_020dea4c(), &title[1], body, name, n);
    func_02047224(func_02042ecc(data_027e018c), 0);
}
#pragma thumb reset
