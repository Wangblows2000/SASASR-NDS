// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

extern "C" {
struct VCls {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
};
}
struct UnkClass_02023438 : VCls {
    u32 f4;
    u8 *f8;
    u8 fc[0x218 - 0xc];
    s32 f218;
};
extern "C" u8 *gRace;
extern "C" void MissionMode_FinishAllRacers(void *);
extern "C" void MissionMode_UpdateStars(void *, s32);
extern "C" void GateList_Update(void *, void *);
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
        GateList_Update(p->fc, p->f8);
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
