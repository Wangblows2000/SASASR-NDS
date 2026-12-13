#include <nitro/types.h>

#define REG32_0207eea0(a) (*(vu32 *)(a))
#define REG16_0207eea0(a) (*(vu16 *)(a))

void func_020ce32c(int a);
void func_020cf720(int a);
void func_020cf870(int a);
void func_020ce3d0(int a, int b, int c);
void func_020ce430(vu32 *reg, int v);
void func_020ce510(vu16 *reg, int v, int w);
void func_020cfcac(int a);
void func_020cfd08(int a);
void func_020ce41c(int a);
void func_0208cdb0(void);
void func_0208dd28(void);
void func_0208de4c(void);
void func_0208c5e0(void);
void func_020ce394(void);

#pragma thumb on
void func_0207eea0(void)
{
    func_020ce32c(0);
    func_020cf720(1);
    func_020cf870(2);
    func_020ce3d0(1, 0, 0);

    REG32_0207eea0(0x04000000) &= 0xffffe0ff;
    REG32_0207eea0(0x04000000) &= 0xffff1fff;
    func_020ce430((vu32 *)0x0400006c, 0);
    REG32_0207eea0(0x04000000) = (REG32_0207eea0(0x04000000) & 0xffcfffef) | 0x00200010;
    REG16_0207eea0(0x04000008) &= 0xffbf;
    REG16_0207eea0(0x0400000a) &= 0xffbf;
    REG16_0207eea0(0x0400000c) &= 0xffbf;
    REG16_0207eea0(0x0400000e) &= 0xffbf;
    REG32_0207eea0(0x04000010) = 0;
    REG32_0207eea0(0x04000014) = 0;
    REG32_0207eea0(0x04000018) = 0;
    REG32_0207eea0(0x0400001c) = 0;
    func_020ce510((vu16 *)0x04000050, 0x3f, 0x10);
    func_020cfcac(0x80);
    func_020cfd08(0x100);
    func_020ce41c(0);

    REG32_0207eea0(0x04001000) &= 0xffffe0ff;
    REG32_0207eea0(0x04001000) &= 0xffff1fff;
    func_020ce430((vu32 *)0x0400106c, 0);
    REG32_0207eea0(0x04001000) = (REG32_0207eea0(0x04001000) & 0xffcfffef) | 0x10;
    REG16_0207eea0(0x04001008) &= 0xffbf;
    REG16_0207eea0(0x0400100a) &= 0xffbf;
    REG16_0207eea0(0x0400100c) &= 0xffbf;
    REG16_0207eea0(0x0400100e) &= 0xffbf;
    REG32_0207eea0(0x04001010) = 0;
    REG32_0207eea0(0x04001014) = 0;
    REG32_0207eea0(0x04001018) = 0;
    REG32_0207eea0(0x0400101c) = 0;
    func_020ce510((vu16 *)0x04001050, 0x3f, 0x10);

    REG16_0207eea0(0x04000008) = (REG16_0207eea0(0x04000008) & 0x43) | 0x0c00;
    REG16_0207eea0(0x0400000a) = (REG16_0207eea0(0x0400000a) & 0x43) | 0x0d08;
    REG16_0207eea0(0x0400000c) = (REG16_0207eea0(0x0400000c) & 0x43) | 0x0e10;
    REG16_0207eea0(0x0400000e) = (REG16_0207eea0(0x0400000e) & 0x43) | 0x0f10;
    REG16_0207eea0(0x04001008) = (REG16_0207eea0(0x04001008) & 0x43) | 0x0c00;
    REG16_0207eea0(0x0400100a) = (REG16_0207eea0(0x0400100a) & 0x43) | 0x0d00;
    REG16_0207eea0(0x0400100c) = (REG16_0207eea0(0x0400100c) & 0x43) | 0x0e00;
    REG16_0207eea0(0x0400100e) = (REG16_0207eea0(0x0400100e) & 0x43) | 0x0f00;

    REG32_0207eea0(0x04000000) &= 0xc7ffffff;
    REG32_0207eea0(0x04000000) &= 0xf8ffffff;
    REG16_0207eea0(0x04000304) &= ~0x8000;
    func_0208cdb0();
    func_0208dd28();
    func_0208de4c();
    func_0208c5e0();
    func_020ce394();
    REG32_0207eea0(0x04001000) |= 0x10000;
    func_020ce32c(1);
}
#pragma thumb reset
