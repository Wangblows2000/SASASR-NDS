// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_02023438 : VCls {
    u32 f4;
    u8 *f8;
    u8 fc[0x218 - 0xc];
    s32 f218;
};
extern "C" u8 *gRace;
extern "C" void MissionMode_FinishAllRacers(void *);
extern "C" void MissionMode_UpdateStars(void *, s32);
extern "C" void GateList_Update(void *);
extern "C" void MissionMode_StoreResult(void *);
extern "C" void Race_SetState(void *, s32);
extern "C" void Hud_HideOverlays(void *);
extern "C" s32 Race_GetTimer(void *);
extern "C" void MissionEndMessages_PlayResult(void *, void *, s32);
extern "C" void MissionEndMessages_ShowFinish(void *);
extern "C" void MissionMode_SetFailed(void *);
extern "C" void MissionMode_ShowTimeOutMessage(void *);
#pragma thumb on
extern "C" void MissionHitContestMode_Update(UnkClass_02023438 *p) {
    if (p->f218 == 0) {
        MissionMode_FinishAllRacers(p);
    }
    MissionMode_UpdateStars(p, 1);
    if (p->f8[0xacc] == 0) {
        GateList_Update(p->fc);
    }
    if (p->f8[0xacc] != 0) {
        p->v7c();
        MissionMode_StoreResult(p);
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    p->v78();
    if (p->f8[0xacc] != 0) {
        if (Race_GetTimer(gRace)) {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), p->f8, 1);
            MissionEndMessages_ShowFinish(*(void **)(gRace + 0x5c));
        } else {
            MissionEndMessages_PlayResult(*(void **)(gRace + 0x5c), p->f8, 0);
            MissionMode_SetFailed(p);
            MissionMode_ShowTimeOutMessage(p);
        }
    }
    p->v6c();
}
#pragma thumb reset
