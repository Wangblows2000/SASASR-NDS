#include <nitro/types.h>

typedef struct {
    u8 pad[0xb08];
    s32 fb08;
} UnkG_0200741c;

extern UnkG_0200741c *data_027e0064;
extern char data_02103310[];
extern u8 data_02118c0c[];

void func_020d680c(char *, const char *, ...);
void func_02064ac0(void *, u32, u32, u32, s32, s32);

#pragma thumb on

void func_0200741c(u8 *o, u32 t, u32 best)
{
    if (data_027e0064->fb08 == 0x10) {
        return;
    }
    func_020d680c((char *)(o + 0x2c), data_02103310, t / 3600, (t % 3600) / 60, (t % 60) * 100 / 6);
    if (t == best || best == (u32)-1 || best == 0) {
        func_02064ac0(data_02118c0c, 0x635b0e5b, 0xc294600c, 0x63e919ba, 0, 1);
    } else if (t > best) {
        func_02064ac0(data_02118c0c, 0x635b0e5b, 0x54de029f, 0x6ba3b817, 0, 1);
    } else {
        func_02064ac0(data_02118c0c, 0x635b0e5b, 0xed7d937d, 0x8cd55edd, 0, 1);
    }
}

#pragma thumb reset
