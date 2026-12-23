#include <nitro/types.h>

s32 NameHash_FromString(void *self, const char *s); /* hash of s */
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */

extern s32 sProjectileTuning[];
extern s32 kProjectileRacerTypeHash[];
extern s32 kDegToRad_Projectile[];
extern s32 sProjectileTypes[];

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
void __sinit_Projectile_cpp(void)
{
    const char *s;

    sProjectileTuning[1] = 0x3244;
    kDegToRad_Projectile[0] = FX_Div(FX_Mul(0x3244, sProjectileTuning[2]), sProjectileTuning[0]);
    s = data_02104efc;
    sProjectileTuning[31] = NameHash_FromString(kProjectileRacerTypeHash, s);
    sProjectileTypes[2] = 0x2000;
    sProjectileTypes[7] = 0;
    sProjectileTypes[8] = 0xc8000;
    s = data_02104f04;
    sProjectileTypes[9] = NameHash_FromString(&sProjectileTypes[9], s);
    sProjectileTypes[12] = 0x2000;
    sProjectileTypes[17] = 0x1e000;
    sProjectileTypes[18] = 1;
    sProjectileTypes[19] = -1;
    sProjectileTypes[22] = 0x2000;
    sProjectileTypes[27] = 0x1e000;
    sProjectileTypes[28] = 1;
    sProjectileTypes[29] = -1;
    sProjectileTypes[32] = 0x2000;
    sProjectileTypes[37] = 0x1e000;
    sProjectileTypes[38] = 1;
    sProjectileTypes[39] = -1;
    sProjectileTypes[42] = 0x2000;
    sProjectileTypes[47] = 0x1e000;
    sProjectileTypes[48] = 1;
    sProjectileTypes[49] = -1;
    sProjectileTypes[52] = 0x4000;
    sProjectileTypes[57] = 0;
    sProjectileTypes[58] = 0x190000;
    sProjectileTypes[59] = -1;
    sProjectileTypes[62] = 0x800;
    sProjectileTypes[67] = 0x1e000;
    sProjectileTypes[68] = 0;
    sProjectileTypes[69] = -1;
    sProjectileTypes[72] = 0x8000;
    sProjectileTypes[77] = 0x1e000;
    sProjectileTypes[78] = 0x96000;
    sProjectileTypes[79] = -1;
    sProjectileTypes[82] = 0x8000;
    sProjectileTypes[87] = 0x1e000;
    sProjectileTypes[88] = 0x96000;
    sProjectileTypes[89] = -1;
    sProjectileTypes[92] = 0x14000;
    sProjectileTypes[97] = 0x19000;
    sProjectileTypes[98] = 1;
    sProjectileTypes[99] = -1;
    sProjectileTypes[102] = 0x14000;
    sProjectileTypes[107] = 0x19000;
    sProjectileTypes[108] = 1;
    sProjectileTypes[109] = -1;
    sProjectileTypes[112] = 0x1000;
    sProjectileTypes[117] = 0x28000;
    sProjectileTypes[118] = 0;
    s = data_02104f10;
    sProjectileTypes[119] = NameHash_FromString(&sProjectileTypes[119], s);
    sProjectileTypes[122] = 0x1000;
    sProjectileTypes[127] = 0;
    sProjectileTypes[128] = 0xc8000;
    s = data_02104f20;
    sProjectileTypes[129] = NameHash_FromString(&sProjectileTypes[129], s);
    sProjectileTypes[132] = 0x2000;
    sProjectileTypes[137] = 0x1e000;
    sProjectileTypes[138] = 1;
    sProjectileTypes[139] = -1;
    sProjectileTypes[142] = 0xa000;
    sProjectileTypes[147] = 0x1e000;
    sProjectileTypes[148] = 1;
    sProjectileTypes[149] = -1;
    sProjectileTypes[152] = 0xa000;
    sProjectileTypes[157] = 0x1e000;
    sProjectileTypes[158] = 1;
    sProjectileTypes[159] = -1;
    sProjectileTypes[162] = 0x1000;
    sProjectileTypes[167] = 0;
    sProjectileTypes[168] = 0xc8000;
    s = data_02104f30;
    sProjectileTypes[169] = NameHash_FromString(&sProjectileTypes[169], s);
    sProjectileTypes[172] = 0x2000;
    sProjectileTypes[177] = 0x1e000;
    sProjectileTypes[178] = 0xc8000;
    sProjectileTypes[179] = -1;
    sProjectileTypes[182] = 0x4000;
    sProjectileTypes[187] = 0;
    sProjectileTypes[188] = 0;
    sProjectileTypes[189] = -1;
    sProjectileTypes[192] = 0x4000;
    sProjectileTypes[197] = 0;
    sProjectileTypes[198] = 0;
    sProjectileTypes[199] = -1;
    sProjectileTypes[202] = 0x8000;
    sProjectileTypes[207] = 0;
    sProjectileTypes[208] = 0;
    sProjectileTypes[209] = -1;
}
#pragma thumb reset
#pragma section init end
