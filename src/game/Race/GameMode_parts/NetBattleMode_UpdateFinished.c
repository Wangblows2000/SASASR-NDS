// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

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
struct UnkClass_02024568 : VCls {
    u32 f4;
    void *f8;
    u32 fc;
    u32 f10[4];
    u32 f20;
};
extern "C" u8 *gRace;
extern "C" void NetBattleMode_EliminateDisconnectedRacers(void *);
extern "C" void NetBattleMode_SortRanking(void *);
extern "C" s32 Race_CountStillRacing(void *);
extern "C" s32 Race_HasAllRacerResults(void *);
extern "C" void Race_SendRacerResult(void *, void *);
extern "C" void ResultsPanel_Update(void *, s32);
#pragma thumb on
extern "C" void NetBattleMode_UpdateFinished(UnkClass_02024568 *p) {
    s32 r;
    NetBattleMode_EliminateDisconnectedRacers(p);
    r = Race_CountStillRacing(gRace);
    NetBattleMode_SortRanking(p);
    p->v84();
    p->v80();
    if (r == 0 || *(volatile u32 *)DSSHARED(0x02fffc3c) > p->f20 + 180) {
#ifdef PLATFORM_DC
        LocalMode_SendResults();
#else
        Race_SendRacerResult(gRace, p->f8);
#endif
    }
    ResultsPanel_Update(*(void **)(gRace + 0x58), (r > 0 || Race_HasAllRacerResults(gRace) == 0) ? 1 : 0);
}
#pragma thumb reset
