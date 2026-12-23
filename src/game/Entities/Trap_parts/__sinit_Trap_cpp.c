// data: 0x0210722c-0x0210724c
#include <nitro/types.h>
#include "game/Entities/Trap.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* This unit owns these variables; CW addresses them all from the first one. */
#pragma explicit_zero_data on
s32 k360_Trap = 0x168000;
s32 kTrapHashSpeaker2 = 0;
s32 kPi_Trap = 0;
s32 kTrapHashBalloon = 0;
s32 kTrapHashBalloon2 = 0;
s32 kTrapHashBanana = 0;
s32 kTrapHashMonkeyBall = 0;
s32 kTrapHashSpeaker = 0;

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Trap_cpp(void)
{
    const char *s;

    kPi_Trap = 0x3244;
    data_021071ac[16] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(0x3244, data_021071ac[18]), k360_Trap);
    s = data_021074d0;
    data_021071ac[7] = NameHash_FromString(kTrapHashType, s);
    s = data_021074d8;
    data_021071ac[17] = NameHash_FromString(kTrapHashEnemy, s);
    s = data_021074e0;
    data_021071ac[6] = NameHash_FromString(kTrapHashPopup, s);
    s = data_021074e8;
    data_021071ac[8] = NameHash_FromString(kTrapHashObstacle, s);
    ((s32 *)kTrapAssets)[1] = -1;
    ((s32 *)kTrapAssets)[2] = -1;
    ((s32 *)kTrapAssets)[3] = -1;
    s = data_021074f4;
    ((s32 *)kTrapAssets)[5] = NameHash_FromString(data_02107354, s);
    s = data_02107500;
    ((s32 *)kTrapAssets)[6] = NameHash_FromString(data_02107358, s);
    s = data_0210750c;
    ((s32 *)kTrapAssets)[7] = NameHash_FromString(data_0210735c, s);
    ((s32 *)kTrapAssets)[9] = NameHash_FromString(data_02107364, data_0210751c);
    s = data_02107528;
    ((s32 *)kTrapAssets)[10] = NameHash_FromString(data_02107368, s);
    s = data_02107534;
    ((s32 *)kTrapAssets)[11] = NameHash_FromString(data_0210736c, s);
    s = data_02107544;
    ((s32 *)kTrapAssets)[13] = NameHash_FromString(data_02107374, s);
    s = data_02107550;
    ((s32 *)kTrapAssets)[14] = NameHash_FromString(data_02107378, s);
    s = data_0210755c;
    ((s32 *)kTrapAssets)[15] = NameHash_FromString(data_0210737c, s);
    s = data_0210756c;
    ((s32 *)kTrapAssets)[17] = NameHash_FromString(data_02107384, s);
    s = data_02107578;
    ((s32 *)kTrapAssets)[18] = NameHash_FromString(data_02107388, s);
    ((s32 *)kTrapAssets)[19] = -1;
    s = data_02107588;
    ((s32 *)kTrapAssets)[21] = NameHash_FromString(data_02107394, s);
    s = data_02107594;
    ((s32 *)kTrapAssets)[22] = NameHash_FromString(data_02107398, s);
    ((s32 *)kTrapAssets)[23] = -1;
    s = data_021075a4;
    ((s32 *)kTrapAssets)[25] = NameHash_FromString(data_021073a4, s);
    s = data_021075b8;
    ((s32 *)kTrapAssets)[26] = NameHash_FromString(data_021073a8, s);
    ((s32 *)kTrapAssets)[27] = -1;
    s = data_021075cc;
    ((s32 *)kTrapAssets)[29] = NameHash_FromString(data_021073b4, s);
    s = data_021075e0;
    ((s32 *)kTrapAssets)[30] = NameHash_FromString(data_021073b8, s);
    ((s32 *)kTrapAssets)[31] = -1;
    s = data_021075f4;
    data_021073c0[1] = NameHash_FromString(data_021073c4, s);
    s = data_02107600;
    data_021073c0[2] = NameHash_FromString(data_021073c8, s);
    s = data_0210760c;
    data_021073c0[3] = NameHash_FromString(data_021073cc, s);
    s = data_0210761c;
    data_021073c0[5] = NameHash_FromString(data_021073d4, s);
    s = data_0210762c;
    data_021073c0[6] = NameHash_FromString(data_021073d8, s);
    data_021073c0[7] = -1;
    s = data_02107640;
    data_021073c0[9] = NameHash_FromString(data_021073e4, s);
    s = data_0210764c;
    data_021073c0[10] = NameHash_FromString(data_021073e8, s);
    s = data_02107658;
    data_021073c0[11] = NameHash_FromString(data_021073ec, s);
    data_021073c0[13] = NameHash_FromString(data_021073f4, data_0210751c);
    data_021073c0[14] = -1;
    data_021073c0[15] = -1;
    data_021073c0[17] = NameHash_FromString(data_02107404, data_0210751c);
    data_021073c0[18] = -1;
    data_021073c0[19] = -1;
    data_021073c0[21] = NameHash_FromString(data_02107414, data_0210751c);
    data_021073c0[22] = -1;
    data_021073c0[23] = -1;
    s = data_0210766c;
    data_021073c0[25] = NameHash_FromString(data_02107424, s);
    s = data_0210767c;
    data_021073c0[26] = NameHash_FromString(data_02107428, s);
    data_021073c0[27] = -1;
    s = data_0210768c;
    data_021073c0[29] = NameHash_FromString(data_02107434, s);
    s = data_0210769c;
    data_021073c0[30] = NameHash_FromString(data_02107438, s);
    data_021073c0[31] = -1;
    s = data_021076ac;
    data_02107440[1] = NameHash_FromString(data_02107444, s);
    s = data_021076bc;
    data_02107440[2] = NameHash_FromString(data_02107448, s);
    data_02107440[3] = -1;
    s = data_021076cc;
    data_02107440[5] = NameHash_FromString(data_02107454, s);
    s = data_021076dc;
    data_02107440[6] = NameHash_FromString(data_02107458, s);
    data_02107440[7] = -1;
    s = data_021076ec;
    data_02107440[9] = NameHash_FromString(data_02107464, s);
    s = data_021076f8;
    data_02107440[10] = NameHash_FromString(data_02107468, s);
    s = data_02107708;
    data_02107440[11] = NameHash_FromString(data_0210746c, s);
    data_02107440[13] = -1;
    data_02107440[14] = -1;
    data_02107440[15] = -1;
    data_02107440[17] = -1;
    data_02107440[18] = -1;
    data_02107440[19] = -1;
    data_02107440[21] = -1;
    data_02107440[22] = -1;
    data_02107440[23] = -1;
    s = data_0210771c;
    data_021071ac[31] = NameHash_FromString(kTrapHashGimmickType, s);
    s = data_02107728;
    data_021071ac[30] = NameHash_FromString(kTrapHashEgg, s);
    s = data_0210772c;
    data_021071ac[29] = NameHash_FromString(kTrapHashCrow, s);
    s = data_02107734;
    data_021071ac[28] = NameHash_FromString(kTrapHashCrab, s);
    s = data_0210773c;
    data_021071ac[27] = NameHash_FromString(kTrapHashChopperFish, s);
    s = data_02107748;
    data_021071ac[26] = NameHash_FromString(kTrapHashBumper, s);
    s = data_02107750;
    data_021071ac[25] = NameHash_FromString(kTrapHashSpring, s);
    s = data_02107758;
    data_021071ac[24] = NameHash_FromString(kTrapHashLeftFlipper, s);
    s = data_02107764;
    data_021071ac[23] = NameHash_FromString(kTrapHashRightFlipper, s);
    s = data_02107774;
    data_021071ac[22] = NameHash_FromString(kTrapHashRobot, s);
    s = data_0210777c;
    data_021071ac[19] = NameHash_FromString(kTrapHashSentryGun, s);
    s = data_02107788;
    data_021071ac[3] = NameHash_FromString(kTrapHashZombie1, s);
    s = data_02107790;
    data_021071ac[20] = NameHash_FromString(kTrapHashZombie2, s);
    s = data_02107798;
    data_021071ac[4] = NameHash_FromString(kTrapHashRudie, s);
    s = data_021077a0;
    data_021071ac[1] = NameHash_FromString(kTrapHashPolice, s);
    s = data_021077a8;
    kTrapHashSpeaker = NameHash_FromString(&kTrapHashSpeaker, s);
    s = data_021077b0;
    kTrapHashSpeaker2 = NameHash_FromString(&kTrapHashSpeaker2, s);
    s = data_021077bc;
    kTrapHashBalloon = NameHash_FromString(&kTrapHashBalloon, s);
    s = data_021077c4;
    kTrapHashBalloon2 = NameHash_FromString(&kTrapHashBalloon2, s);
    s = data_021077d0;
    kTrapHashBanana = NameHash_FromString(&kTrapHashBanana, s);
    s = data_021077d8;
    kTrapHashMonkeyBall = NameHash_FromString(&kTrapHashMonkeyBall, s);
    s = data_021077e4;
    data_021071ac[14] = NameHash_FromString(kTrapHashPot, s);
    s = data_021077e8;
    data_021071ac[13] = NameHash_FromString(kTrapHashPot2, s);
}
#pragma thumb reset
#pragma section init end
