#include <nitro/types.h>

s32 func_0203b000(void *self, const char *s); /* hash of s */
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */

extern s32 data_02104a24[];
extern s32 data_02104aa0[];
extern s32 data_02104aa4[];
extern s32 data_02104b00[];

extern const char data_02104efc[];
extern const char data_02104f04[];
extern const char data_02104f10[];
extern const char data_02104f20[];
extern const char data_02104f30[];

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ead64(void)
{
    const char *s;

    data_02104a24[1] = 0x3244;
    data_02104aa4[0] = func_020cd8e8(func_020ce1a4(0x3244, data_02104a24[2]), data_02104a24[0]);
    s = data_02104efc;
    data_02104a24[31] = func_0203b000(data_02104aa0, s);
    data_02104b00[2] = 0x2000;
    data_02104b00[7] = 0;
    data_02104b00[8] = 0xc8000;
    s = data_02104f04;
    data_02104b00[9] = func_0203b000(&data_02104b00[9], s);
    data_02104b00[12] = 0x2000;
    data_02104b00[17] = 0x1e000;
    data_02104b00[18] = 1;
    data_02104b00[19] = -1;
    data_02104b00[22] = 0x2000;
    data_02104b00[27] = 0x1e000;
    data_02104b00[28] = 1;
    data_02104b00[29] = -1;
    data_02104b00[32] = 0x2000;
    data_02104b00[37] = 0x1e000;
    data_02104b00[38] = 1;
    data_02104b00[39] = -1;
    data_02104b00[42] = 0x2000;
    data_02104b00[47] = 0x1e000;
    data_02104b00[48] = 1;
    data_02104b00[49] = -1;
    data_02104b00[52] = 0x4000;
    data_02104b00[57] = 0;
    data_02104b00[58] = 0x190000;
    data_02104b00[59] = -1;
    data_02104b00[62] = 0x800;
    data_02104b00[67] = 0x1e000;
    data_02104b00[68] = 0;
    data_02104b00[69] = -1;
    data_02104b00[72] = 0x8000;
    data_02104b00[77] = 0x1e000;
    data_02104b00[78] = 0x96000;
    data_02104b00[79] = -1;
    data_02104b00[82] = 0x8000;
    data_02104b00[87] = 0x1e000;
    data_02104b00[88] = 0x96000;
    data_02104b00[89] = -1;
    data_02104b00[92] = 0x14000;
    data_02104b00[97] = 0x19000;
    data_02104b00[98] = 1;
    data_02104b00[99] = -1;
    data_02104b00[102] = 0x14000;
    data_02104b00[107] = 0x19000;
    data_02104b00[108] = 1;
    data_02104b00[109] = -1;
    data_02104b00[112] = 0x1000;
    data_02104b00[117] = 0x28000;
    data_02104b00[118] = 0;
    s = data_02104f10;
    data_02104b00[119] = func_0203b000(&data_02104b00[119], s);
    data_02104b00[122] = 0x1000;
    data_02104b00[127] = 0;
    data_02104b00[128] = 0xc8000;
    s = data_02104f20;
    data_02104b00[129] = func_0203b000(&data_02104b00[129], s);
    data_02104b00[132] = 0x2000;
    data_02104b00[137] = 0x1e000;
    data_02104b00[138] = 1;
    data_02104b00[139] = -1;
    data_02104b00[142] = 0xa000;
    data_02104b00[147] = 0x1e000;
    data_02104b00[148] = 1;
    data_02104b00[149] = -1;
    data_02104b00[152] = 0xa000;
    data_02104b00[157] = 0x1e000;
    data_02104b00[158] = 1;
    data_02104b00[159] = -1;
    data_02104b00[162] = 0x1000;
    data_02104b00[167] = 0;
    data_02104b00[168] = 0xc8000;
    s = data_02104f30;
    data_02104b00[169] = func_0203b000(&data_02104b00[169], s);
    data_02104b00[172] = 0x2000;
    data_02104b00[177] = 0x1e000;
    data_02104b00[178] = 0xc8000;
    data_02104b00[179] = -1;
    data_02104b00[182] = 0x4000;
    data_02104b00[187] = 0;
    data_02104b00[188] = 0;
    data_02104b00[189] = -1;
    data_02104b00[192] = 0x4000;
    data_02104b00[197] = 0;
    data_02104b00[198] = 0;
    data_02104b00[199] = -1;
    data_02104b00[202] = 0x8000;
    data_02104b00[207] = 0;
    data_02104b00[208] = 0;
    data_02104b00[209] = -1;
}
#pragma thumb reset
#pragma section init end
