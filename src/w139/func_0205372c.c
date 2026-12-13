#include <nitro/types.h>

#pragma thumb on

typedef struct UnkArg_0205372c {
    u8 pad0[0xc];
    char **val;    /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
} UnkArg_0205372c;

typedef struct { u32 w[3]; } UnkId_0205372c;

extern void *data_027e018c;
extern u8 *data_027e0064;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
BOOL func_020442d8(void *);
void func_020753a4(UnkId_0205372c *out, u64 id);
s32 func_02015598(u8 *p, UnkId_0205372c *id, s32 a, s32 b);
void func_0206c650(void *p, s32 v);

void func_0205372c(s32 p0, UnkArg_0205372c *p1) {
    s32 i;
    const char *str;
    u64 total;
    u64 mult;
    s32 pos;
    UnkId_0205372c id;
    if (func_02042fb8(data_027e018c) != 3 || func_020442d8(func_02042ec8(data_027e018c))) {
        str = p1->val[0];
        total = 0;
        mult = 1;
        for (i = 11, pos = 13; i >= 0; i--, pos--) {
            total += mult * (str[pos] - '0');
            mult *= 10;
            if (pos == 10 || pos == 5) pos--;
        }
        func_020753a4(&id, total);
        func_0206c650(p1->f14, func_02015598(data_027e0064 + 0x26c, &id, 1, 0));
    } else {
        func_0206c650(p1->f14, 3);
    }
}

#pragma thumb reset
