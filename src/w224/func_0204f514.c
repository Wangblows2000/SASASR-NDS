#include <nitro/types.h>

typedef struct {
    void *a;
    void *b;
    s32 c;
    void *d;
    s32 e;
} UnkArgs_0204f514;

extern void *data_027e018c;
extern u8 *data_027e0064;
BOOL func_02042fb8(void *);
void *func_02043154(void *);
void func_02041810(void *);
BOOL func_02042d08(void *, UnkArgs_0204f514 *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_0204f514(void *unused, u8 *o)
{
    UnkArgs_0204f514 args;
    if (func_02042fb8(data_027e018c) == 0) {
        u8 *q;
        u8 *a;
        func_02041810(func_02043154(data_027e018c));
        q = data_027e0064 + 0x118;
        a = 0;
        if (q != 0)
            a = q + 0x154;
        args.a = a;
        args.b = data_027e0064 + 0x2ac;
        args.c = 0x40;
        args.d = data_027e0064 + 0x5cc;
        args.e = 0x14;
        if (func_02042d08(data_027e018c, &args)) {
            func_0206c650(o + 0x14, 1);
            return;
        }
    }
    func_0206c650(o + 0x14, 0);
}
#pragma thumb reset
