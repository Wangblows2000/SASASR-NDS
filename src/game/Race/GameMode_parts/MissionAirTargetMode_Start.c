// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/EntityManager.h"
#include "game/Race/Race.h"

typedef struct UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets;

#pragma thumb on
static inline NameHash getHash(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.hash = NameHash_FromString(&sMissionEndMarkerTypeHash, data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}
void MissionAirTargetMode_Start(UnkClass_02022b34 *p) {
    u8 *r;
    s32 i;
    r = ((u8 * (*)(void *, u32))EntityManager_FindFirstByType)(data_027e0060, getHash().hash);
    if (r != NULL) {
        *(u32 *)((*(u8 * *)&gGameData) + 0xbe4) = *(u32 *)(r + 0x68);
    }
    for (i = 0; i < p->fc; i++) {
        p->f14[i]->vt[14](p->f14[i], 0);
    }
    MissionAirTargetMode_AdvanceTargets((UnkStruct_02022d3c_MissionAirTargetMode_AdvanceTargets *)p, 1);
}
#pragma thumb reset
