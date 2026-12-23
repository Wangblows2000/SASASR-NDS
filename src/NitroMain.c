#include <nitro/types.h>
#include "w13/rand.h"

extern UnkRand_w13 data_02115134;
extern UnkRand_w13 data_0211514c;

void func_020ce1a0(void);
void func_020ce234(void);
void func_020d7d48(void);
void func_020d7ec0(void);
void func_020d6a20(void);
void func_020ce360(void);
void func_020e03b0(void);
void func_020ce32c(s32);
void func_0203b080(void);
void func_020d89f8(void);
void func_020d8af0(u32 *);
void func_020166b8(void);
void func_02016760(void);

#pragma thumb on

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline void RandInit(UnkRand_w13 *c, u64 seed)
{
    c->x = seed;
    c->mul = 0x5d588b656c078965ULL;
    c->add = 0x269ec3ULL;
}

/* The SDK start-up code (Entry) jumps here; NitroSDK programs call it NitroMain. */
void NitroMain(void)
{
    u32 t[3];
    u32 seed;

    func_020ce1a0();
    *(vu16 *)0x04000304 = (u16)((*(vu16 *)0x04000304 & 0xfffffdf1) | 0x20e);
    func_020ce234();
    func_020d7d48();
    func_020d7ec0();
    func_020d6a20();
    func_020ce360();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    if (!IsMode2()) {
        func_020e03b0();
    }
    func_020ce32c(1);
    func_0203b080();
    {
        u16 old = *(vu16 *)0x04000208;
        *(vu16 *)0x04000208 = 1;
        (void)old;
    }
    func_020d89f8();
    func_020d8af0(t);
    seed = t[0] + t[1] + t[2];
    RandInit(&data_02115134, seed);
    RandInit(&data_0211514c, seed);
    func_020166b8();
    func_02016760();
}

#pragma thumb reset
