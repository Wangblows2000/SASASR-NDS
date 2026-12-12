#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkPkt_020517d8;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_020517d8 *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_020517d8;

typedef struct {
    u8 pad0[0x58];
    u16 f58;
    u8 pad5a[2];
    u8 a : 4;
    u8 b : 4;
    u8 c : 4;
    u8 d : 4;
} UnkCfg_020517d8;

extern void *data_027e018c;
void func_0206c650(void *, s32);
void *func_02042f34(void *);
s32 func_02042fb8(void *);
void *func_02042ed4(void *);
void func_02042d9c(void *, s32, s32);
u8 *func_02042ecc(void *);
UnkCfg_020517d8 *func_02047200(void *);
void func_020405a4(void *, s32);
s32 func_02040588(void *);
BOOL func_02040598(void *);
void func_02047224(void *, s32);
void func_020471d0(void *);

#pragma thumb on
void func_020517d8(void *unused, UnkArg_020517d8 *arg)
{
    func_0206c650(arg->f14, 0);
    if (func_02042f34(data_027e018c) == 0 && func_02042fb8(data_027e018c) == 0 &&
        func_02042ed4(data_027e018c) != 0) {
        UnkCfg_020517d8 *c;
        func_02042d9c(data_027e018c, 0, 2);
        func_02042ecc(data_027e018c)[0x31d7] = 0;
        func_02047200(func_02042ecc(data_027e018c))->f58 = 1;
        func_020405a4(func_02042f34(data_027e018c), 1);
        c = func_02047200(func_02042ecc(data_027e018c));
        c->a = (u8)arg->pkt->f0;
        c->b = (u8)arg->pkt->f4;
        c->c = (u8)arg->pkt->f8;
        c->d = (u8)arg->pkt->fc;
    }
    if (func_02042f34(data_027e018c) != 0 && func_02040588(func_02042f34(data_027e018c)) == 3 &&
        func_02040598(func_02042f34(data_027e018c))) {
        func_02047224(func_02042ecc(data_027e018c), 0);
        func_020471d0(func_02042ecc(data_027e018c));
        func_0206c650(arg->f14, 1);
    }
}
#pragma thumb reset
