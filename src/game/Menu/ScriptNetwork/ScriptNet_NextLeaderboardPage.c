#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1335];
    u8 f1335;
    u8 pad1336[0x1344 - 0x1336];
    u32 f1344;
} UnkObj_02051944;

typedef struct {
    u32 f0;
    UnkObj_02051944 *f4;
} UnkG_02051944;

extern UnkG_02051944 gLeaderboardTimes;

#pragma thumb on
void ScriptNet_NextLeaderboardPage(void)
{
    u32 n;
    UnkObj_02051944 *obj = gLeaderboardTimes.f4;
    if (obj != 0) {
        u32 v;
        n = obj->f1335 / 6u;
        if (n % 6u == 0)
            n--;
        v = obj->f1344 + 1;
        if (v > n) {
            obj->f1344 = 0;
            return;
        }
        obj->f1344 = v;
    }
}
#pragma thumb reset
