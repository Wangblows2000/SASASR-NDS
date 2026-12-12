#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
} UnkArg_02055060;

extern char data_0210902c[];
extern void *data_02115168;
void func_02055058(void);
void func_020c0d3c(void (*cb)(void), u32, u32 *);
u32 func_020d014c(void);
float _ffltu(u32 v);
s32 func_020cd8e8(s32 a, s32 b);
s32 func_020ce1a4(s32 a, s32 b);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_0203b3e4(void *, s32, s32, s32, u32, char *);
void func_0206c650(void *, s32);

#define U2F(x) ((x) != 0 ? 0.5f + _ffltu((x) << 12) : _ffltu((x) << 12) - 0.5f)

#pragma thumb on
void func_02055060(void *unused, UnkArg_02055060 *arg)
{
    u32 val = 0;
    char buf[0x40];
    float f;
    func_020c0d3c(func_02055058, 0, &val);
    f = U2F(func_020d014c());
    {
        s32 pct = 0x64000 - func_020ce1a4(func_020cd8e8((s32)U2F(val), (s32)f), 0x64000);
        func_020d680c(buf, data_0210902c, pct >> 12);
    }
    func_0203b3e4(data_02115168, 0, 1, 0xbb, 0x00ffffff, buf);
    func_0206c650(arg->f14, 0);
}
#pragma thumb reset
