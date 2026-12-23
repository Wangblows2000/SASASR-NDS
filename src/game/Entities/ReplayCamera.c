#include <nitro/types.h>
#include "game/Entities/ReplayCamera.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/types.h"

#pragma thumb on

s32 ReplayCamera_Init(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x50) = 0;
    ((s32 (*)())Entity_Init)(p0, p1);
    return 1;
}

void ReplayCamera_SetBoolProperty(ReplayCamera *p, Hash_02032200 h, u8 v)
{
    if (h.v == kIntroCamHash)
        p->isTourPoint = v;
}

s32 ReplayCamera_PostInit(s32 p0) {
    Race_AddCameraPoint((Race *)*(u32 *)((u8 *)&gRace), (VecFx32 *)((u8 *)p0 + 0x4), *(u8 *)((u8 *)p0 + 0x50));
    return 0;
}

void ReplayCamera_Update(void) {
}

void ReplayCamera_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sReplayCameraTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sReplayCameraTypeHash, data_02106d84);
        *(u32 *)sReplayCameraTypeHash = t0;
        *(u32 *)sReplayCameraTypeHashGuard = (*(u32 *)sReplayCameraTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sReplayCameraTypeHash;
}

s32 ReplayCamera_dtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    return (s32)p0;
}

s32 _ZdlPv();

s32 ReplayCamera_deletingDtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

