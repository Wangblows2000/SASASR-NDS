#include <nitro/types.h>

typedef struct {
    s32 val;
    s32 thr;
} UnkPair_020570a4;

typedef struct {
    UnkPair_020570a4 e[30];
} UnkTab_020570a4;

extern const UnkTab_020570a4 kAttenuationTable;

#pragma thumb on
s32 AudioUtil_VolumeToAttenuation(s32 *p)
{
    UnkTab_020570a4 t = kAttenuationTable;
    s32 i;
    t.e[0].thr = 4003;
    t.e[1].thr = 3898;
    t.e[2].thr = 3781;
    t.e[3].thr = 3651;
    t.e[4].thr = 3507;
    t.e[5].thr = 3348;
    t.e[6].thr = 3175;
    t.e[7].thr = 2986;
    t.e[8].thr = 2783;
    t.e[9].thr = 2566;
    t.e[10].thr = 2338;
    t.e[11].thr = 2101;
    t.e[12].thr = 1857;
    t.e[13].thr = 1612;
    t.e[14].thr = 1369;
    t.e[15].thr = 1135;
    t.e[16].thr = 915;
    t.e[17].thr = 714;
    t.e[18].thr = 537;
    t.e[19].thr = 387;
    t.e[20].thr = 266;
    t.e[21].thr = 172;
    t.e[22].thr = 105;
    t.e[23].thr = 59;
    t.e[24].thr = 31;
    t.e[25].thr = 14;
    t.e[26].thr = 6;
    t.e[27].thr = 2;
    t.e[28].thr = 1;
    for (i = 0; i < 30; i++) {
        if (*p > t.e[i].thr) {
            return t.e[i].val;
        }
    }
    return 10000;
}
#pragma thumb reset
