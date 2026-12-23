#include <nitro/types.h>

#define REG32_0207eea0(a) (*(vu32 *)(a))
#define REG16_0207eea0(a) (*(vu16 *)(a))

void GX_VBlankIntr(int a);
void GX_SetBankForBG(int a);
void GX_SetBankForOBJ(int a);
void GX_SetGraphicsMode(int a, int b, int c);
void GXx_SetMasterBrightness_(vu32 *reg, int v);
void G2x_SetBlendBrightness_(vu16 *reg, int v, int w);
void GX_SetBankForSubBG(int a);
void GX_SetBankForSubOBJ(int a);
void GXS_SetGraphicsMode(int a);
void DWCUtilText_Init(void);
void DWCUtilOam_Init(void);
void DWCUtilObjVram_Init(void);
void DWCUtilObj_Init(void);
void GX_DispOn(void);

#pragma thumb on
void DWCUtil_InitGraphics(void)
{
    GX_VBlankIntr(0);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);

    REG32_0207eea0(0x04000000) &= 0xffffe0ff;
    REG32_0207eea0(0x04000000) &= 0xffff1fff;
    GXx_SetMasterBrightness_((vu32 *)0x0400006c, 0);
    REG32_0207eea0(0x04000000) = (REG32_0207eea0(0x04000000) & 0xffcfffef) | 0x00200010;
    REG16_0207eea0(0x04000008) &= 0xffbf;
    REG16_0207eea0(0x0400000a) &= 0xffbf;
    REG16_0207eea0(0x0400000c) &= 0xffbf;
    REG16_0207eea0(0x0400000e) &= 0xffbf;
    REG32_0207eea0(0x04000010) = 0;
    REG32_0207eea0(0x04000014) = 0;
    REG32_0207eea0(0x04000018) = 0;
    REG32_0207eea0(0x0400001c) = 0;
    G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x3f, 0x10);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(0);

    REG32_0207eea0(0x04001000) &= 0xffffe0ff;
    REG32_0207eea0(0x04001000) &= 0xffff1fff;
    GXx_SetMasterBrightness_((vu32 *)0x0400106c, 0);
    REG32_0207eea0(0x04001000) = (REG32_0207eea0(0x04001000) & 0xffcfffef) | 0x10;
    REG16_0207eea0(0x04001008) &= 0xffbf;
    REG16_0207eea0(0x0400100a) &= 0xffbf;
    REG16_0207eea0(0x0400100c) &= 0xffbf;
    REG16_0207eea0(0x0400100e) &= 0xffbf;
    REG32_0207eea0(0x04001010) = 0;
    REG32_0207eea0(0x04001014) = 0;
    REG32_0207eea0(0x04001018) = 0;
    REG32_0207eea0(0x0400101c) = 0;
    G2x_SetBlendBrightness_((vu16 *)0x04001050, 0x3f, 0x10);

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
    DWCUtilText_Init();
    DWCUtilOam_Init();
    DWCUtilObjVram_Init();
    DWCUtilObj_Init();
    GX_DispOn();
    REG32_0207eea0(0x04001000) |= 0x10000;
    GX_VBlankIntr(1);
}
#pragma thumb reset
