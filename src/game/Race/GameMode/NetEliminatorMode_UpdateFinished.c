// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_020240c4 : VCls {
    u32 f4;
    void *f8;
    u32 fc;
    u32 f10;
};
extern "C" u8 *gRace;
extern "C" void NetEliminatorMode_EliminateDisconnectedRacers(void);
extern "C" s32 Race_CountStillRacing(void *);
extern "C" s32 Race_HasAllRacerResults(void *);
extern "C" void Race_SendRacerResult(void *, void *);
extern "C" void ResultsPanel_Update(void *, s32);
#pragma thumb on
extern "C" void NetEliminatorMode_UpdateFinished(UnkClass_020240c4 *p) {
    s32 r;
    u8 *g;
    NetEliminatorMode_EliminateDisconnectedRacers();
    r = Race_CountStillRacing(gRace);
    p->v84();
    p->v78();
    g = gRace;
    if (r == 0 || *(volatile u32 *)0x02fffc3c > p->f10 + 180) {
        Race_SendRacerResult(g, p->f8);
    }
    ResultsPanel_Update(*(void **)(gRace + 0x58), (r > 0 || Race_HasAllRacerResults(gRace) == 0) ? 1 : 0);
}
#pragma thumb reset
